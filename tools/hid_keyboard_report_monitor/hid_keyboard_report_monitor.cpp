#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <setupapi.h>
#include <hidsdi.h>
#include <hidpi.h>
#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <cmath>

#pragma comment(lib, "setupapi.lib")
#pragma comment(lib, "hid.lib")

static constexpr USHORT TARGET_VID = 0x320F;
static constexpr USHORT TARGET_PID = 0x5000;
static constexpr DWORD DURATION_SECONDS = 20;

struct KeyboardCollection {
    std::wstring path;
    USHORT reportBytes = 0;
};

static std::wstring winError(DWORD code) {
    wchar_t* p = nullptr;
    FormatMessageW(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM |
        FORMAT_MESSAGE_IGNORE_INSERTS, nullptr, code, 0, (LPWSTR)&p, 0, nullptr);
    std::wstring s = p ? p : L"Unknown error";
    if (p) LocalFree(p);
    while (!s.empty() && (s.back() == L'\r' || s.back() == L'\n')) s.pop_back();
    return s;
}

static std::vector<KeyboardCollection> enumerateKeyboardCollections() {
    std::vector<KeyboardCollection> out;
    GUID guid{}; HidD_GetHidGuid(&guid);
    HDEVINFO set = SetupDiGetClassDevsW(&guid, nullptr, nullptr,
        DIGCF_PRESENT | DIGCF_DEVICEINTERFACE);
    if (set == INVALID_HANDLE_VALUE) {
        std::wcerr << L"SetupDiGetClassDevs failed: " << winError(GetLastError()) << L"\n";
        return out;
    }

    for (DWORD i = 0;; ++i) {
        SP_DEVICE_INTERFACE_DATA id{}; id.cbSize = sizeof(id);
        if (!SetupDiEnumDeviceInterfaces(set, nullptr, &guid, i, &id)) {
            if (GetLastError() == ERROR_NO_MORE_ITEMS) break;
            continue;
        }

        DWORD needed = 0;
        SetupDiGetDeviceInterfaceDetailW(set, &id, nullptr, 0, &needed, nullptr);
        if (!needed) continue;
        std::vector<BYTE> storage(needed);
        auto* detail = reinterpret_cast<SP_DEVICE_INTERFACE_DETAIL_DATA_W*>(storage.data());
        detail->cbSize = sizeof(*detail);
        if (!SetupDiGetDeviceInterfaceDetailW(set, &id, detail, needed, nullptr, nullptr))
            continue;

        HANDLE h = CreateFileW(detail->DevicePath, GENERIC_READ,
            FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING,
            FILE_ATTRIBUTE_NORMAL, nullptr);
        if (h == INVALID_HANDLE_VALUE) continue;

        HIDD_ATTRIBUTES attrs{}; attrs.Size = sizeof(attrs);
        bool matches = HidD_GetAttributes(h, &attrs) &&
            attrs.VendorID == TARGET_VID && attrs.ProductID == TARGET_PID;

        if (matches) {
            PHIDP_PREPARSED_DATA pp = nullptr;
            if (HidD_GetPreparsedData(h, &pp)) {
                HIDP_CAPS caps{};
                if (HidP_GetCaps(pp, &caps) == HIDP_STATUS_SUCCESS &&
                    caps.UsagePage == 0x01 && caps.Usage == 0x06) {
                    out.push_back({detail->DevicePath, caps.InputReportByteLength});
                }
                HidD_FreePreparsedData(pp);
            }
        }
        CloseHandle(h);
    }

    SetupDiDestroyDeviceInfoList(set);
    return out;
}

int wmain() {
    std::wcout << L"GD Input Research - HID Keyboard Report Monitor\n"
        << L"Read-only host-side timing capture; no output or feature reports are sent.\n"
        << L"Target keyboard VID:PID = 320F:5000\n"
        << L"Capture duration: " << DURATION_SECONDS << L" seconds\n\n";

    auto devices = enumerateKeyboardCollections();
    if (devices.empty()) {
        std::wcerr << L"No matching Generic Desktop / Keyboard HID collection found.\n"
            << L"Check that the keyboard is connected and Windows exposes its HID collection.\n";
        return 1;
    }

    for (size_t i = 0; i < devices.size(); ++i) {
        std::wcout << L"[" << i << L"] Keyboard collection, input report bytes="
            << devices[i].reportBytes << L"\n"
            << L"    Device path: " << devices[i].path << L"\n";
    }

    size_t selected = 0;
    if (devices.size() > 1) {
        std::wcout << L"\nMore than one keyboard collection was found. Select the main typing/gameplay keyboard collection.\n"
            << L"Enter collection number: ";
        if (!(std::wcin >> selected) || selected >= devices.size()) {
            std::wcerr << L"Invalid selection.\n";
            return 2;
        }
    }

    const auto& target = devices[selected];
    HANDLE h = CreateFileW(target.path.c_str(), GENERIC_READ,
        FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING,
        FILE_FLAG_OVERLAPPED, nullptr);
    if (h == INVALID_HANDLE_VALUE) {
        DWORD e = GetLastError();
        std::wcerr << L"Shared read open failed: " << winError(e) << L" (" << e << L")\n"
            << L"No exclusive-open fallback will be attempted.\n";
        return 3;
    }

    HANDLE eventHandle = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!eventHandle) {
        std::wcerr << L"CreateEvent failed: " << winError(GetLastError()) << L"\n";
        CloseHandle(h);
        return 4;
    }

    LARGE_INTEGER frequency{}, start{}, previous{};
    QueryPerformanceFrequency(&frequency);
    QueryPerformanceCounter(&start);
    std::vector<BYTE> buffer(std::max<USHORT>(1, target.reportBytes));
    std::vector<double> intervals;

    std::ofstream csv("hid_keyboard_reports.csv", std::ios::out | std::ios::trunc);
    if (!csv) {
        std::wcerr << L"Could not create hid_keyboard_reports.csv in the current directory.\n";
        CloseHandle(eventHandle);
        CloseHandle(h);
        return 5;
    }
    csv << "report_index,qpc_ticks,elapsed_us,interval_us,report_hex\n";

    unsigned long long count = 0;
    bool failed = false;
    DWORD failureCode = 0;

    std::wcout << L"\nMonitoring for 20 seconds. Tap Up Arrow, F, N, and W individually during the capture.\n"
        << L"Keep the keyboard connected. This program only reads HID input reports.\n";

    while (true) {
        LARGE_INTEGER now{}; QueryPerformanceCounter(&now);
        double elapsedSeconds = static_cast<double>(now.QuadPart - start.QuadPart) /
            static_cast<double>(frequency.QuadPart);
        double remainingSeconds = DURATION_SECONDS - elapsedSeconds;
        if (remainingSeconds <= 0.0) break;

        ResetEvent(eventHandle);
        OVERLAPPED ov{}; ov.hEvent = eventHandle;
        DWORD bytesRead = 0;
        BOOL immediate = ReadFile(h, buffer.data(), static_cast<DWORD>(buffer.size()),
            &bytesRead, &ov);

        if (!immediate) {
            DWORD e = GetLastError();
            if (e != ERROR_IO_PENDING) {
                failed = true; failureCode = e; break;
            }
            DWORD waitMs = static_cast<DWORD>(std::max(1.0, std::ceil(remainingSeconds * 1000.0)));
            DWORD waitResult = WaitForSingleObject(eventHandle, waitMs);
            if (waitResult != WAIT_OBJECT_0) {
                CancelIoEx(h, &ov);
                GetOverlappedResult(h, &ov, &bytesRead, TRUE);
                if (waitResult == WAIT_FAILED) {
                    failed = true; failureCode = GetLastError();
                }
                break;
            }
            if (!GetOverlappedResult(h, &ov, &bytesRead, FALSE)) {
                failed = true; failureCode = GetLastError(); break;
            }
        }

        LARGE_INTEGER completed{}; QueryPerformanceCounter(&completed);
        if (bytesRead == 0) continue;

        ++count;
        double elapsedUs = (completed.QuadPart - start.QuadPart) * 1000000.0 /
            static_cast<double>(frequency.QuadPart);
        double intervalUs = previous.QuadPart
            ? (completed.QuadPart - previous.QuadPart) * 1000000.0 /
              static_cast<double>(frequency.QuadPart)
            : 0.0;
        if (previous.QuadPart) intervals.push_back(intervalUs);
        previous = completed;

        csv << count << "," << completed.QuadPart << ","
            << std::fixed << std::setprecision(3) << elapsedUs << ","
            << intervalUs << ",";
        for (DWORD i = 0; i < bytesRead; ++i) {
            if (i) csv << " ";
            csv << std::hex << std::uppercase << std::setw(2) << std::setfill('0')
                << static_cast<unsigned>(buffer[i]) << std::dec;
        }
        csv << "\n";
    }

    csv.close();
    CloseHandle(eventHandle);
    CloseHandle(h);

    std::wcout << L"\nCapture complete. Reports received: " << count << L"\n"
        << L"CSV: hid_keyboard_reports.csv\n";
    if (failed) {
        std::wcerr << L"Read stopped because of: " << winError(failureCode)
            << L" (" << failureCode << L")\n";
    }

    if (!intervals.empty()) {
        std::sort(intervals.begin(), intervals.end());
        double sum = 0.0;
        for (double value : intervals) sum += value;
        auto percentile = [&](double p) {
            size_t index = static_cast<size_t>(std::ceil(p * intervals.size())) - 1;
            return intervals[std::min(index, intervals.size() - 1)];
        };
        std::wcout << L"Inter-report completion intervals (microseconds):\n"
            << L"  mean:   " << sum / intervals.size() << L"\n"
            << L"  median: " << percentile(0.50) << L"\n"
            << L"  p95:    " << percentile(0.95) << L"\n"
            << L"  p99:    " << percentile(0.99) << L"\n"
            << L"  min:    " << intervals.front() << L"\n"
            << L"  max:    " << intervals.back() << L"\n";
    } else {
        std::wcout << L"No interval statistics available (fewer than two reports).\n";
    }

    std::wcout << L"\nIMPORTANT: These timestamps are when this process observed completed HID reads.\n"
        << L"They include Windows/HID stack delivery and application scheduling. They are not\n"
        << L"USB bus timestamps, physical switch timestamps, or Geometry Dash event timestamps.\n";
    return failed ? 6 : 0;
}
