// Measurement-only Windows Raw Input logger.
// Observes ordinary HID mouse and keyboard events; never injects, blocks, delays, or changes input.
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <algorithm>
#include <atomic>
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
HWND monitor_window = nullptr;
std::mutex output_mutex;
std::unordered_map<HANDLE, unsigned> device_numbers;
unsigned next_device_number = 1;
std::map<std::string, std::vector<double>> down_times_ms;
std::map<std::string, std::vector<double>> hold_durations_ms;
std::map<std::pair<unsigned, USHORT>, double> held_keys;
std::uint64_t event_index = 0;

unsigned device_number_for(HANDLE device) {
    auto it = device_numbers.find(device);
    if (it == device_numbers.end())
        it = device_numbers.emplace(device, next_device_number++).first;
    return it->second;
}

double elapsed_ms_now() {
    LARGE_INTEGER now{};
    QueryPerformanceCounter(&now);
    return 1000.0 * static_cast<double>(now.QuadPart - start_qpc.QuadPart) /
           static_cast<double>(qpc_frequency.QuadPart);
}

std::string mouse_button_name(USHORT flag) {
    switch (flag) {
    case RI_MOUSE_LEFT_BUTTON_DOWN: case RI_MOUSE_LEFT_BUTTON_UP: return "mouse_left";
    case RI_MOUSE_RIGHT_BUTTON_DOWN: case RI_MOUSE_RIGHT_BUTTON_UP: return "mouse_right";
    case RI_MOUSE_MIDDLE_BUTTON_DOWN: case RI_MOUSE_MIDDLE_BUTTON_UP: return "mouse_middle";
    case RI_MOUSE_BUTTON_4_DOWN: case RI_MOUSE_BUTTON_4_UP: return "mouse_x1";
    case RI_MOUSE_BUTTON_5_DOWN: case RI_MOUSE_BUTTON_5_UP: return "mouse_x2";
    default: return "mouse_unknown";
    }
}

std::string key_name(USHORT vk) {
    switch (vk) {
    case VK_UP: return "UP";
    case 'F': return "F";
    case 'N': return "N";
    case 'W': return "W";
    case VK_SPACE: return "SPACE";
    case VK_LEFT: return "LEFT";
    case VK_RIGHT: return "RIGHT";
    case VK_DOWN: return "DOWN";
    default: return "VK_" + std::to_string(vk);
    }
}

void write_event(unsigned device, const char* event, const std::string& control,
                 SHORT wheel_delta = 0) {
    const double ms = elapsed_ms_now();
    std::lock_guard<std::mutex> lock(output_mutex);
    ++event_index;
    csv << event_index << ',' << std::fixed << std::setprecision(6) << ms << ','
        << event << ',' << control << ',' << device << ',' << wheel_delta << '\n';
    csv.flush();
    if (std::string(event) == "down") down_times_ms[control].push_back(ms);
}

void process_mouse(const RAWINPUT& input) {
    const auto& m = input.data.mouse;
    const USHORT f = m.usButtonFlags;
    const unsigned device = device_number_for(input.header.hDevice);
    const USHORT downs[] = {RI_MOUSE_LEFT_BUTTON_DOWN, RI_MOUSE_RIGHT_BUTTON_DOWN,
        RI_MOUSE_MIDDLE_BUTTON_DOWN, RI_MOUSE_BUTTON_4_DOWN, RI_MOUSE_BUTTON_5_DOWN};
    const USHORT ups[] = {RI_MOUSE_LEFT_BUTTON_UP, RI_MOUSE_RIGHT_BUTTON_UP,
        RI_MOUSE_MIDDLE_BUTTON_UP, RI_MOUSE_BUTTON_4_UP, RI_MOUSE_BUTTON_5_UP};
    for (USHORT flag : downs) if (f & flag) write_event(device, "down", mouse_button_name(flag));
    for (USHORT flag : ups) if (f & flag) write_event(device, "up", mouse_button_name(flag));
    if (f & RI_MOUSE_WHEEL) write_event(device, "wheel", "mouse_vertical", static_cast<SHORT>(m.usButtonData));
    if (f & RI_MOUSE_HWHEEL) write_event(device, "hwheel", "mouse_horizontal", static_cast<SHORT>(m.usButtonData));
}

void process_keyboard(const RAWINPUT& input) {
    const auto& k = input.data.keyboard;
    if (k.VKey == 0xFF || k.VKey == VK_SHIFT || k.VKey == VK_CONTROL || k.VKey == VK_MENU)
        return;
    const unsigned device = device_number_for(input.header.hDevice);
    const std::string name = "key_" + key_name(k.VKey);
    const auto held_id = std::make_pair(device, k.VKey);
    const bool is_up = (k.Flags & RI_KEY_BREAK) != 0;
    const double now = elapsed_ms_now();

    if (!is_up) {
        // Ignore OS key-repeat messages while a key is already held.
        if (held_keys.find(held_id) != held_keys.end()) return;
        held_keys[held_id] = now;
        write_event(device, "down", name);
    } else {
        auto it = held_keys.find(held_id);
        if (it == held_keys.end()) return;
        const double duration = now - it->second;
        held_keys.erase(it);
        write_event(device, "up", name);
        std::lock_guard<std::mutex> lock(output_mutex);
        hold_durations_ms[name].push_back(duration);
    }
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
                else if (raw->header.dwType == RIM_TYPEKEYBOARD) process_keyboard(*raw);
            }
        }
        return DefWindowProcW(hwnd, msg, wp, lp);
    }
    if (msg == WM_CLOSE) { DestroyWindow(hwnd); return 0; }
    if (msg == WM_DESTROY) { running = false; PostQuitMessage(0); return 0; }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

double percentile(std::vector<double> values, double p) {
    if (values.empty()) return 0.0;
    std::sort(values.begin(), values.end());
    const double pos = p * static_cast<double>(values.size() - 1);
    const auto lo = static_cast<std::size_t>(std::floor(pos));
    const auto hi = static_cast<std::size_t>(std::ceil(pos));
    return values[lo] * (1.0 - (pos - lo)) + values[hi] * (pos - lo);
}

void print_stats(const std::string& name, const std::vector<double>& values,
                 const char* label) {
    if (values.empty()) return;
    const double mean = std::accumulate(values.begin(), values.end(), 0.0) / values.size();
    double sum_sq = 0.0;
    for (double v : values) sum_sq += (v - mean) * (v - mean);
    const double sd = std::sqrt(sum_sq / values.size());
    const auto mm = std::minmax_element(values.begin(), values.end());
    std::cout << name << " (" << values.size() << " " << label << "): mean=" << mean
              << " ms, median=" << percentile(values, 0.50)
              << " ms, p95=" << percentile(values, 0.95)
              << " ms, p99=" << percentile(values, 0.99)
              << " ms, stddev=" << sd << " ms, min=" << *mm.first
              << " ms, max=" << *mm.second << " ms\n";
}

void print_summary() {
    std::cout << "\n--- Host-observed press interval summary ---\n";
    for (const auto& entry : down_times_ms) {
        std::vector<double> intervals;
        for (std::size_t i = 1; i < entry.second.size(); ++i)
            intervals.push_back(entry.second[i] - entry.second[i - 1]);
        print_stats(entry.first, intervals, "intervals");
    }
    std::cout << "\n--- Host-observed key hold duration summary ---\n";
    for (const auto& entry : hold_durations_ms)
        print_stats(entry.first, entry.second, "holds");
}
}

int wmain(int argc, wchar_t* argv[]) {
    const std::wstring output_path = argc > 1 ? argv[1] : L"input_events.csv";
    csv.open(output_path, std::ios::out | std::ios::trunc);
    if (!csv) { std::wcerr << L"Could not open output file: " << output_path << L"\n"; return 1; }
    csv << "event_index,qpc_elapsed_ms,event,control,device_index,wheel_delta\n";
    if (!QueryPerformanceFrequency(&qpc_frequency) || !QueryPerformanceCounter(&start_qpc)) {
        std::cerr << "QueryPerformanceCounter is unavailable.\n"; return 1;
    }

    const wchar_t* class_name = L"GDInputResearchRawInputWindow";
    WNDCLASSW wc{};
    wc.lpfnWndProc = window_proc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = class_name;
    if (!RegisterClassW(&wc)) { std::cerr << "RegisterClassW failed: " << GetLastError() << "\n"; return 1; }
    HWND hwnd = CreateWindowExW(0, class_name, L"GD Input Research Monitor",
        0, 0, 0, 0, 0, nullptr, nullptr, wc.hInstance, nullptr);
    if (!hwnd) { std::cerr << "CreateWindowExW failed: " << GetLastError() << "\n"; return 1; }
    monitor_window = hwnd;

    RAWINPUTDEVICE devices[2]{};
    devices[0].usUsagePage = 0x01; devices[0].usUsage = 0x02; // Mouse
    devices[1].usUsagePage = 0x01; devices[1].usUsage = 0x06; // Keyboard
    for (auto& d : devices) { d.dwFlags = RIDEV_INPUTSINK; d.hwndTarget = hwnd; }
    if (!RegisterRawInputDevices(devices, 2, sizeof(RAWINPUTDEVICE))) {
        std::cerr << "RegisterRawInputDevices failed: " << GetLastError() << "\n";
        DestroyWindow(hwnd); return 1;
    }

    std::wcout << L"Keyboard + mouse Raw Input monitor running. Output: " << output_path << L"\n"
               << L"Test UP, F, N, and W keys. Press Enter here to stop.\n"
               << L"Events are observational only; no input is injected, blocked, or modified.\n";

    std::thread stop_thread([] {
        std::wstring line; std::getline(std::wcin, line);
        if (monitor_window) PostMessageW(monitor_window, WM_CLOSE, 0, 0);
    });
    MSG msg{};
    while (running && GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg); DispatchMessageW(&msg);
    }
    if (stop_thread.joinable()) stop_thread.join();
    csv.close();
    print_summary();
    std::wcout << L"\nSaved raw events to " << output_path << L"\n";
    return 0;
}
