// GD Input Research - USB Inspector v2 (read-only)
// Queries accessible USB hubs, connected-port speed, and configuration endpoint descriptors.
// bInterval is a descriptor setting, NOT measured packet timing or latency.
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <winioctl.h>
#include <setupapi.h>
// Define the USB hub interface GUID here instead of importing an external symbol.
#include <initguid.h>
#include <usbiodef.h>
#include <usb.h>
#include <usbioctl.h>
#include <cstddef>
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <iomanip>
#include <algorithm>

#pragma comment(lib, "setupapi.lib")

// USB_DEVICE_SPEED values are zero-based in the Windows SDK:
 // UsbLowSpeed=0, UsbFullSpeed=1, UsbHighSpeed=2,
 // UsbSuperSpeed=3, UsbSuperSpeedPlus=4.
std::wstring speedName(UCHAR speed) {
    switch (speed) {
    case 0: return L"Low (1.5 Mbps)";
    case 1: return L"Full (12 Mbps)";
    case 2: return L"High (480 Mbps)";
    case 3: return L"SuperSpeed (5 Gbps)";
    case 4: return L"SuperSpeedPlus";
    default: return L"Unknown";
    }
}

std::wstring hx(unsigned v, int width = 2) {
    std::wstringstream x;
    x << L"0x" << std::uppercase << std::hex << std::setw(width)
      << std::setfill(L'0') << v;
    return x.str();
}

std::wstring transfer(BYTE attributes) {
    switch (attributes & 3) {
    case 0: return L"Control";
    case 1: return L"Isochronous";
    case 2: return L"Bulk";
    default: return L"Interrupt";
    }
}

bool getPorts(HANDLE hub, ULONG& count) {
    USB_NODE_INFORMATION info{};
    info.NodeType = UsbHub;
    DWORD returned = 0;
    if (!DeviceIoControl(hub, IOCTL_USB_GET_NODE_INFORMATION,
        &info, sizeof(info), &info, sizeof(info), &returned, nullptr)) {
        return false;
    }
    count = info.u.HubInformation.HubDescriptor.bNumberOfPorts;
    return true;
}

// The SDK structure ends in a variable-length PipeList. Allocate extra space
// rather than placing that structure (with its flexible array) on the stack.
bool getConn(HANDLE hub, ULONG port, USB_NODE_CONNECTION_INFORMATION_EX*& info,
             std::vector<ULONG_PTR>& storage) {
    const size_t bytes = sizeof(USB_NODE_CONNECTION_INFORMATION_EX)
        + sizeof(USB_PIPE_INFO) * 32;
    storage.assign((bytes + sizeof(ULONG_PTR) - 1) / sizeof(ULONG_PTR), 0);
    info = reinterpret_cast<USB_NODE_CONNECTION_INFORMATION_EX*>(storage.data());
    info->ConnectionIndex = port;
    DWORD returned = 0;
    return DeviceIoControl(hub, IOCTL_USB_GET_NODE_CONNECTION_INFORMATION_EX,
        info, sizeof(USB_NODE_CONNECTION_INFORMATION_EX),
        info, static_cast<DWORD>(bytes), &returned, nullptr) != FALSE;
}

bool descriptor(HANDLE hub, ULONG port, UCHAR type, UCHAR index, USHORT length,
                std::vector<BYTE>& output) {
    const size_t header = offsetof(USB_DESCRIPTOR_REQUEST, Data);
    std::vector<BYTE> buffer(header + length, 0);
    auto* request = reinterpret_cast<USB_DESCRIPTOR_REQUEST*>(buffer.data());
    request->ConnectionIndex = port;
    request->SetupPacket.bmRequest = 0x80;
    request->SetupPacket.bRequest = USB_REQUEST_GET_DESCRIPTOR;
    request->SetupPacket.wValue = static_cast<USHORT>((type << 8) | index);
    request->SetupPacket.wIndex = 0;
    request->SetupPacket.wLength = length;

    DWORD returned = 0;
    if (!DeviceIoControl(hub, IOCTL_USB_GET_DESCRIPTOR_FROM_NODE_CONNECTION,
        buffer.data(), static_cast<DWORD>(buffer.size()),
        buffer.data(), static_cast<DWORD>(buffer.size()), &returned, nullptr)) {
        return false;
    }
    if (returned <= header) return false;
    const size_t received = std::min<size_t>(length, returned - header);
    output.assign(buffer.begin() + header, buffer.begin() + header + received);
    return !output.empty();
}

void configReport(HANDLE hub, ULONG port, std::wofstream& report) {
    std::vector<BYTE> first;
    constexpr USHORT configHeaderLength = 9;
    if (!descriptor(hub, port, USB_CONFIGURATION_DESCRIPTOR_TYPE, 0,
                    configHeaderLength, first) || first.size() < configHeaderLength) {
        report << L"  Configuration descriptor unavailable (IOCTL may be unsupported).\n";
        return;
    }

    const USHORT totalLength =
        static_cast<USHORT>(first[2] | (static_cast<USHORT>(first[3]) << 8));
    const UCHAR configurationValue = first[5];
    const UCHAR interfaceCount = first[4];

    std::vector<BYTE> raw;
    if (totalLength < configHeaderLength ||
        !descriptor(hub, port, USB_CONFIGURATION_DESCRIPTOR_TYPE, 0, totalLength, raw)) {
        report << L"  Full configuration descriptor unavailable.\n";
        return;
    }

    report << L"  Configuration value=" << static_cast<unsigned>(configurationValue)
           << L", interfaces=" << static_cast<unsigned>(interfaceCount)
           << L", bytes=" << totalLength << L"\n";

    int currentInterface = -1;
    unsigned endpointCount = 0;
    for (size_t offset = 0; offset + 2 <= raw.size();) {
        const BYTE length = raw[offset];
        const BYTE type = raw[offset + 1];
        if (length < 2 || offset + length > raw.size()) break;

        // Standard USB interface descriptor: 9 bytes.
        if (type == USB_INTERFACE_DESCRIPTOR_TYPE && length >= 9) {
            currentInterface = raw[offset + 2];
            report << L"    Interface " << currentInterface
                   << L" alt=" << static_cast<unsigned>(raw[offset + 3])
                   << L" class=" << hx(raw[offset + 5])
                   << L" subclass=" << hx(raw[offset + 6])
                   << L" protocol=" << hx(raw[offset + 7]) << L"\n";
        }
        // Standard USB endpoint descriptor: 7 bytes.
        else if (type == USB_ENDPOINT_DESCRIPTOR_TYPE && length >= 7) {
            const BYTE address = raw[offset + 2];
            const BYTE attributes = raw[offset + 3];
            const USHORT packetSize = static_cast<USHORT>(
                raw[offset + 4] | (static_cast<USHORT>(raw[offset + 5]) << 8));
            const BYTE interval = raw[offset + 6];
            ++endpointCount;

            report << L"      Endpoint " << hx(address)
                   << L" interface=" << currentInterface
                   << L" " << ((address & 0x80) ? L"IN" : L"OUT")
                   << L" type=" << transfer(attributes)
                   << L" maxPacket=" << (packetSize & 0x07ff)
                   << L" bInterval=" << static_cast<unsigned>(interval) << L"\n";
        }
        offset += length;
    }
    if (!endpointCount) report << L"    No endpoint descriptors parsed.\n";
}

std::wstring devicePath(HDEVINFO set, SP_DEVICE_INTERFACE_DATA& interfaceData) {
    DWORD required = 0;
    SetupDiGetDeviceInterfaceDetailW(set, &interfaceData, nullptr, 0, &required, nullptr);
    if (!required) return L"";

    std::vector<BYTE> buffer(required);
    auto* detail = reinterpret_cast<SP_DEVICE_INTERFACE_DETAIL_DATA_W*>(buffer.data());
    detail->cbSize = sizeof(SP_DEVICE_INTERFACE_DETAIL_DATA_W);
    if (!SetupDiGetDeviceInterfaceDetailW(set, &interfaceData, detail, required,
                                          nullptr, nullptr)) {
        return L"";
    }
    return detail->DevicePath;
}

int wmain() {
    SYSTEMTIME time{};
    GetLocalTime(&time);

    std::wstringstream filename;
    filename << L"usb_inspector_v2_" << time.wYear
             << std::setw(2) << std::setfill(L'0') << time.wMonth
             << std::setw(2) << time.wDay << L"_"
             << std::setw(2) << time.wHour
             << std::setw(2) << time.wMinute
             << std::setw(2) << time.wSecond << L".txt";

    std::wofstream report(filename.str());
    if (!report) {
        std::wcerr << L"Cannot create report in current folder.\n";
        return 1;
    }

    report << L"GD INPUT RESEARCH - USB INSPECTOR v2\nGenerated "
           << time.wYear << L"-" << time.wMonth << L"-" << time.wDay
           << L" " << time.wHour << L":" << time.wMinute << L":"
           << time.wSecond << L"\n\n";

    HDEVINFO set = SetupDiGetClassDevsW(&GUID_DEVINTERFACE_USB_HUB, nullptr, nullptr,
        DIGCF_PRESENT | DIGCF_DEVICEINTERFACE);
    if (set == INVALID_HANDLE_VALUE) {
        report << L"Hub enumeration failed: " << GetLastError() << L"\n";
        return 1;
    }

    unsigned hubsOpened = 0, connectedPorts = 0, knownMatches = 0;
    for (DWORD index = 0;; ++index) {
        SP_DEVICE_INTERFACE_DATA interfaceData{};
        interfaceData.cbSize = sizeof(interfaceData);
        if (!SetupDiEnumDeviceInterfaces(set, nullptr, &GUID_DEVINTERFACE_USB_HUB,
                                         index, &interfaceData)) {
            if (GetLastError() == ERROR_NO_MORE_ITEMS) break;
            continue;
        }

        const std::wstring path = devicePath(set, interfaceData);
        if (path.empty()) continue;

        HANDLE hub = CreateFileW(path.c_str(), GENERIC_WRITE,
            FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, 0, nullptr);
        if (hub == INVALID_HANDLE_VALUE) {
            hub = CreateFileW(path.c_str(), 0, FILE_SHARE_READ | FILE_SHARE_WRITE,
                nullptr, OPEN_EXISTING, 0, nullptr);
        }
        if (hub == INVALID_HANDLE_VALUE) {
            report << L"Hub " << index << L" open failed, error=" << GetLastError() << L"\n";
            continue;
        }

        ++hubsOpened;
        ULONG portCount = 0;
        report << L"==================================================\nHUB "
               << index << L"\n" << path << L"\n";
        if (!getPorts(hub, portCount)) {
            report << L"Port query failed, error=" << GetLastError() << L"\n";
            CloseHandle(hub);
            continue;
        }
        report << L"Ports: " << portCount << L"\n";

        for (ULONG port = 1; port <= portCount; ++port) {
            USB_NODE_CONNECTION_INFORMATION_EX* connection = nullptr;
            std::vector<ULONG_PTR> connectionStorage;
            if (!getConn(hub, port, connection, connectionStorage) ||
                connection->ConnectionStatus != DeviceConnected) {
                continue;
            }

            ++connectedPorts;
            const auto& device = connection->DeviceDescriptor;
            const bool keyboard = device.idVendor == 0x320F && device.idProduct == 0x5000;
            const bool mouse = device.idVendor == 0x04D9 && device.idProduct == 0xFC38;
            if (keyboard || mouse) ++knownMatches;

            report << L"\nPORT " << port << L" CONNECTED"
                   << (keyboard ? L" [RESEARCH KEYBOARD]" : mouse ? L" [RESEARCH MOUSE]" : L"")
                   << L"\n  Speed: " << speedName(connection->Speed)
                   << L" (raw=" << static_cast<unsigned>(connection->Speed) << L")"
                   << L"\n  Address: " << static_cast<unsigned>(connection->DeviceAddress)
                   << L"\n  VID:PID: " << hx(device.idVendor, 4) << L":" << hx(device.idProduct, 4)
                   << L"\n  bcdUSB: " << hx(device.bcdUSB, 4)
                   << L"\n  Class/Subclass/Protocol: " << hx(device.bDeviceClass)
                   << L"/" << hx(device.bDeviceSubClass) << L"/" << hx(device.bDeviceProtocol)
                   << L"\n  Is hub: " << (connection->DeviceIsHub ? L"yes" : L"no") << L"\n";

            configReport(hub, port, report);
        }
        CloseHandle(hub);
    }

    SetupDiDestroyDeviceInfoList(set);
    report << L"\nSUMMARY\nHub interfaces opened: " << hubsOpened
           << L"\nConnected ports examined: " << connectedPorts
           << L"\nKnown keyboard/mouse matches: " << knownMatches
           << L"\n\nLIMITATIONS\n"
           << L"- bInterval is a descriptor value, not measured USB packet timing or jitter.\n"
           << L"- This does not measure switch electrical actuation, keyboard scan/debounce, OS scheduling, or game input latency.\n"
           << L"- Some USB drivers may block descriptor IOCTLs or return incomplete descriptors.\n"
           << L"- This version enumerates accessible hubs and their direct ports; it does not recursively traverse downstream hubs.\n";
    report.close();

    std::wcout << L"USB Inspector v2 finished. Report: " << filename.str()
               << L"\nPaste the report here.\n";
    return 0;
}
