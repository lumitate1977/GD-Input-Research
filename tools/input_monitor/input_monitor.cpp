// Measurement-only Windows Raw Input logger.
// Observes ordinary HID mouse events; never injects, blocks, delays, or changes input.
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <atomic>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <mutex>
#include <numeric>
#include <string>
#include <thread>
#include <unordered_map>
#include <vector>

namespace {
std::ofstream csv;
LARGE_INTEGER qpc_frequency{};
LARGE_INTEGER start_qpc{};
std::atomic<bool> running{true};
std::mutex output_mutex;
std::unordered_map<HANDLE, unsigned> device_numbers;
unsigned next_device_number = 1;
std::map<std::string, std::vector<double>> down_times_ms;
std::uint64_t event_index = 0;

std::string button_name(USHORT flag) {
    switch (flag) {
    case RI_MOUSE_LEFT_BUTTON_DOWN: return "left";
    case RI_MOUSE_LEFT_BUTTON_UP: return "left";
    case RI_MOUSE_RIGHT_BUTTON_DOWN: return "right";
    case RI_MOUSE_RIGHT_BUTTON_UP: return "right";
    case RI_MOUSE_MIDDLE_BUTTON_DOWN: return "middle";
    case RI_MOUSE_MIDDLE_BUTTON_UP: return "middle";
    case RI_MOUSE_BUTTON_4_DOWN: return "x1";
    case RI_MOUSE_BUTTON_4_UP: return "x1";
    case RI_MOUSE_BUTTON_5_DOWN: return "x2";
    case RI_MOUSE_BUTTON_5_UP: return "x2";
    default: return "unknown";
    }
}

void write_event(HANDLE device, const char* action, const std::string& button,
                 SHORT wheel_delta = 0) {
    LARGE_INTEGER now{};
    QueryPerformanceCounter(&now);
    const auto elapsed_ticks = now.QuadPart - start_qpc.QuadPart;
    const double elapsed_ms = 1000.0 * static_cast<double>(elapsed_ticks) /
                              static_cast<double>(qpc_frequency.QuadPart);
    unsigned device_number;
    {
        std::lock_guard<std::mutex> lock(output_mutex);
        auto it = device_numbers.find(device);
        if (it == device_numbers.end())
            it = device_numbers.emplace(device, next_device_number++).first;
        device_number = it->second;
        ++event_index;
        csv << event_index << ',' << elapsed_ticks << ',' << std::fixed
            << std::setprecision(6) << elapsed_ms << ',' << action << ','
            << button << ',' << device_number << ',' << wheel_delta << '\n';
        csv.flush();
        if (std::string(action) == "down")
            down_times_ms[button].push_back(elapsed_ms);
    }
}

void process_mouse(const RAWINPUT& input) {
    const auto& m = input.data.mouse;
    const USHORT f = m.usButtonFlags;
    const HANDLE device = input.header.hDevice;

    const USHORT down_flags[] = {RI_MOUSE_LEFT_BUTTON_DOWN, RI_MOUSE_RIGHT_BUTTON_DOWN,
        RI_MOUSE_MIDDLE_BUTTON_DOWN, RI_MOUSE_BUTTON_4_DOWN, RI_MOUSE_BUTTON_5_DOWN};
    const USHORT up_flags[] = {RI_MOUSE_LEFT_BUTTON_UP, RI_MOUSE_RIGHT_BUTTON_UP,
        RI_MOUSE_MIDDLE_BUTTON_UP, RI_MOUSE_BUTTON_4_UP, RI_MOUSE_BUTTON_5_UP};

    for (USHORT flag : down_flags)
        if (f & flag) write_event(device, "down", button_name(flag));
    for (USHORT flag : up_flags)
        if (f & flag) write_event(device, "up", button_name(flag));

    if (f & RI_MOUSE_WHEEL)
        write_event(device, "wheel", "vertical", static_cast<SHORT>(m.usButtonData));
    if (f & RI_MOUSE_HWHEEL)
        write_event(device, "hwheel", "horizontal", static_cast<SHORT>(m.usButtonData));
}

LRESULT CALLBACK window_proc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_INPUT) {
        UINT size = 0;
        if (GetRawInputData(reinterpret_cast<HRAWINPUT>(lp), RID_INPUT, nullptr,
                            &size, sizeof(RAWINPUTHEADER)) == 0 && size > 0) {
            std::vector<BYTE> buffer(size);
            if (GetRawInputData(reinterpret_cast<HRAWINPUT>(lp), RID_INPUT,
                                buffer.data(), &size, sizeof(RAWINPUTHEADER)) == size) {
                const auto* raw = reinterpret_cast<const RAWINPUT*>(buffer.data());
                if (raw->header.dwType == RIM_TYPEMOUSE) process_mouse(*raw);
            }
        }
        return DefWindowProcW(hwnd, msg, wp, lp);
    }
    if (msg == WM_CLOSE) {
        DestroyWindow(hwnd);
        return 0;
    }
    if (msg == WM_DESTROY) {
        running = false;
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

double percentile(std::vector<double> values, double p) {
    if (values.empty()) return 0.0;
    std::sort(values.begin(), values.end());
    const double position = p * static_cast<double>(values.size() - 1);
    const auto lower = static_cast<std::size_t>(std::floor(position));
    const auto upper = static_cast<std::size_t>(std::ceil(position));
    const double fraction = position - static_cast<double>(lower);
    return values[lower] * (1.0 - fraction) + values[upper] * fraction;
}

void print_summary() {
    std::cout << "\n--- Host-observed button-down interval summary ---\n";
    for (const auto& entry : down_times_ms) {
        const auto& times = entry.second;
        std::vector<double> intervals;
        for (std::size_t i = 1; i < times.size(); ++i)
            intervals.push_back(times[i] - times[i - 1]);
        if (intervals.empty()) {
            std::cout << entry.first << ": fewer than 2 down events\n";
            continue;
        }
        const double mean = std::accumulate(intervals.begin(), intervals.end(), 0.0) /
                            static_cast<double>(intervals.size());
        double sum_sq = 0.0;
        for (double v : intervals) sum_sq += (v - mean) * (v - mean);
        const double sd = std::sqrt(sum_sq / static_cast<double>(intervals.size()));
        const auto mm = std::minmax_element(intervals.begin(), intervals.end());
        std::cout << entry.first << " (" << intervals.size() << " intervals): "
                  << "mean=" << mean << " ms, median=" << percentile(intervals, 0.50)
                  << " ms, p95=" << percentile(intervals, 0.95)
                  << " ms, p99=" << percentile(intervals, 0.99)
                  << " ms, stddev=" << sd << " ms, min=" << *mm.first
                  << " ms, max=" << *mm.second << " ms\n";
    }
}
}

int wmain(int argc, wchar_t* argv[]) {
    const std::wstring output_path = argc > 1 ? argv[1] : L"input_events.csv";
    csv.open(output_path, std::ios::out | std::ios::trunc);
    if (!csv) {
        std::wcerr << L"Could not open output file: " << output_path << L"\n";
        return 1;
    }
    csv << "event_index,qpc_elapsed_ticks,qpc_elapsed_ms,event,button,device_index,wheel_delta\n";

    if (!QueryPerformanceFrequency(&qpc_frequency) ||
        !QueryPerformanceCounter(&start_qpc)) {
        std::cerr << "QueryPerformanceCounter is unavailable.\n";
        return 1;
    }

    const wchar_t* class_name = L"GDInputResearchRawInputWindow";
    WNDCLASSW wc{};
    wc.lpfnWndProc = window_proc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = class_name;
    if (!RegisterClassW(&wc)) {
        std::cerr << "RegisterClassW failed: " << GetLastError() << "\n";
        return 1;
    }
    HWND hwnd = CreateWindowExW(0, class_name, L"GD Input Research Monitor",
        0, 0, 0, 0, 0, HWND_MESSAGE, nullptr, wc.hInstance, nullptr);
    if (!hwnd) {
        std::cerr << "CreateWindowExW failed: " << GetLastError() << "\n";
        return 1;
    }

    RAWINPUTDEVICE rid{};
    rid.usUsagePage = 0x01; // Generic Desktop Controls
    rid.usUsage = 0x02;     // Mouse
    rid.dwFlags = RIDEV_INPUTSINK;
    rid.hwndTarget = hwnd;
    if (!RegisterRawInputDevices(&rid, 1, sizeof(rid))) {
        std::cerr << "RegisterRawInputDevices failed: " << GetLastError() << "\n";
        DestroyWindow(hwnd);
        return 1;
    }

    std::wcout << L"Raw Input monitor running. Output: " << output_path << L"\n"
               << L"Click manually as usual. Press Enter here to stop.\n"
               << L"No input is injected, blocked, or modified.\n";

    std::thread stop_thread([] {
        std::wstring line;
        std::getline(std::wcin, line);
        if (running) PostMessageW(HWND_BROADCAST, WM_NULL, 0, 0);
        running = false;
        // Posting WM_CLOSE to the hidden window is done through its registered class below.
        PostThreadMessageW(GetCurrentThreadId(), WM_QUIT, 0, 0);
    });

    MSG msg{};
    while (running && GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    if (stop_thread.joinable()) stop_thread.detach();
    csv.close();
    print_summary();
    std::wcout << L"\nSaved raw events to " << output_path << L"\n";
    return 0;
}
