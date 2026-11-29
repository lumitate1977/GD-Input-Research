#define WIN32_LEAN_AND_MEAN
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

static constexpr USHORT VID = 0x04D9, PID = 0xFC38;
static constexpr DWORD DURATION_SECONDS = 20;

struct Device { std::wstring path; USHORT reportBytes = 0; };

static std::wstring winError(DWORD code) {
    wchar_t* p = nullptr;
    FormatMessageW(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM |
        FORMAT_MESSAGE_IGNORE_INSERTS, nullptr, code, 0, (LPWSTR)&p, 0, nullptr);
    std::wstring s = p ? p : L"Unknown error";
    if (p) LocalFree(p);
    while (!s.empty() && (s.back() == L'\r' || s.back() == L'\n')) s.pop_back();
    return s;
}

static std::vector<Device> enumerateMice() {
    std::vector<Device> out;
    GUID guid{}; HidD_GetHidGuid(&guid);
    HDEVINFO set = SetupDiGetClassDevsW(&guid, nullptr, nullptr,
        DIGCF_PRESENT | DIGCF_DEVICEINTERFACE);
    if (set == INVALID_HANDLE_VALUE) return out;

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
        if (!SetupDiGetDeviceInterfaceDetailW(set, &id, detail, needed, nullptr, nullptr)) continue;

        HANDLE h = CreateFileW(detail->DevicePath, 0, FILE_SHARE_READ | FILE_SHARE_WRITE,
            nullptr, OPEN_EXISTING, 0, nullptr);
        if (h == INVALID_HANDLE_VALUE) continue;
        HIDD_ATTRIBUTES a{}; a.Size = sizeof(a);
        bool match = HidD_GetAttributes(h, &a) && a.VendorID == VID && a.ProductID == PID;
        CloseHandle(h);
        if (!match) continue;

        h = CreateFileW(detail->DevicePath, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE,
            nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
        if (h == INVALID_HANDLE_VALUE) continue;
        PHIDP_PREPARSED_DATA pp = nullptr;
        if (HidD_GetPreparsedData(h, &pp)) {
            HIDP_CAPS caps{};
            if (HidP_GetCaps(pp, &caps) == HIDP_STATUS_SUCCESS &&
                caps.UsagePage == 0x01 && caps.Usage == 0x02) {
                out.push_back({detail->DevicePath, caps.InputReportByteLength});
            }
            HidD_FreePreparsedData(pp);
        }
        CloseHandle(h);
    }
    SetupDiDestroyDeviceInfoList(set);
    return out;
}

int wmain() {
    std::wcout << L"Read-only HID Mouse Report Monitor\n"
        << L"Target VID:PID 04D9:FC38; capture " << DURATION_SECONDS << L" seconds.\n"
        << L"These are Windows HID read-completion times, not USB bus timestamps.\n\n";
    auto devices = enumerateMice();
    if (devices.empty()) {
        std::wcerr << L"No matching Generic Desktop Mouse HID collection found.\n";
        return 1;
    }
    for (size_t i = 0; i < devices.size(); ++i)
        std::wcout << L"Mouse collection [" << i << L"], input report bytes: "
                   << devices[i].reportBytes << L"\n";

    const auto& d = devices.front();
    HANDLE h = CreateFileW(d.path.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE,
        nullptr, OPEN_EXISTING, FILE_FLAG_OVERLAPPED, nullptr);
    if (h == INVALID_HANDLE_VALUE) {
        DWORD e = GetLastError();
        std::wcerr << L"Shared read open failed: " << winError(e) << L" (" << e << L")\n"
                   << L"No exclusive-open fallback will be attempted.\n";
        return 2;
    }
    HANDLE ev = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!ev) { CloseHandle(h); return 3; }

    LARGE_INTEGER freq{}, start{}, prev{};
    QueryPerformanceFrequency(&freq); QueryPerformanceCounter(&start);
    std::vector<BYTE> buffer(std::max<USHORT>(1, d.reportBytes));
    std::vector<double> intervals;
    std::ofstream csv("hid_mouse_reports.csv", std::ios::trunc);
    if (!csv) { CloseHandle(ev); CloseHandle(h); return 4; }
    csv << "index,qpc_ticks,elapsed_us,interval_us,report_hex\n";
    unsigned long long count = 0;
    bool failed = false; DWORD failure = 0;
    std::wcout << L"\nCapturing. Move the mouse and click normally for 20 seconds...\n";

    for (;;) {
        LARGE_INTEGER now{}; QueryPerformanceCounter(&now);
        if ((now.QuadPart - start.QuadPart) / static_cast<double>(freq.QuadPart)
            >= DURATION_SECONDS) break;

        ResetEvent(ev);
        OVERLAPPED ov{}; ov.hEvent = ev;
        DWORD got = 0;
        BOOL ok = ReadFile(h, buffer.data(), static_cast<DWORD>(buffer.size()), &got, &ov);
        if (!ok) {
            DWORD e = GetLastError();
            if (e != ERROR_IO_PENDING) { failed = true; failure = e; break; }
            LARGE_INTEGER waitNow{}; QueryPerformanceCounter(&waitNow);
            double secondsLeft = DURATION_SECONDS -
                (waitNow.QuadPart - start.QuadPart) / static_cast<double>(freq.QuadPart);
            DWORD waitMs = static_cast<DWORD>(std::max(1.0, std::ceil(secondsLeft * 1000.0)));
            DWORD w = WaitForSingleObject(ev, waitMs);
            if (w != WAIT_OBJECT_0) {
                CancelIoEx(h, &ov);
                GetOverlappedResult(h, &ov, &got, TRUE);
                if (w == WAIT_FAILED) { failed = true; failure = GetLastError(); }
                break;
            }
            if (!GetOverlappedResult(h, &ov, &got, FALSE)) {
                failed = true; failure = GetLastError(); break;
            }
        }
        LARGE_INTEGER done{}; QueryPerformanceCounter(&done);
        if (!got) continue;
        ++count;
        double elapsed = (done.QuadPart - start.QuadPart) * 1e6 / freq.QuadPart;
        double delta = prev.QuadPart ? (done.QuadPart - prev.QuadPart) * 1e6 / freq.QuadPart : 0;
        if (prev.QuadPart) intervals.push_back(delta);
        prev = done;
        csv << count << "," << done.QuadPart << "," << std::fixed << std::setprecision(3)
            << elapsed << "," << delta << ",";
        for (DWORD j = 0; j < got; ++j) {
            if (j) csv << " ";
            csv << std::hex << std::uppercase << std::setw(2) << std::setfill('0')
                << static_cast<unsigned>(buffer[j]) << std::dec;
        }
        csv << "\n";
    }
    csv.close(); CloseHandle(ev); CloseHandle(h);
    std::wcout << L"\nReports received: " << count << L"\nCSV: hid_mouse_reports.csv\n";
    if (failed) std::wcerr << L"Read error: " << winError(failure) << L" (" << failure << L")\n";
    if (!intervals.empty()) {
        std::sort(intervals.begin(), intervals.end());
        double sum = 0; for (double v : intervals) sum += v;
        auto pct = [&](double p) {
            size_t ix = static_cast<size_t>(p * (intervals.size() - 1));
            return intervals[ix];
        };
        std::wcout << L"Completion intervals (us): mean=" << sum / intervals.size()
            << L", median=" << pct(.50) << L", p95=" << pct(.95)
            << L", p99=" << pct(.99) << L", min=" << intervals.front()
            << L", max=" << intervals.back() << L"\n";
    }
    std::wcout << L"\nInterpretation: QPC is sampled when this process observes a completed HID read.\n"
        << L"Values include Windows/HID stack and scheduling effects. They are not USB bus,\n"
        << L"physical switch, or Geometry Dash event timestamps.\n";
    return failed ? 5 : 0;
}
