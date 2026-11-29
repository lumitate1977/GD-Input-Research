# Windows Raw Input monitor

A measurement-only Windows C++ utility that records keyboard and mouse events delivered through Windows Raw Input and timestamps their observation using QueryPerformanceCounter (QPC).

## What it records
- Keyboard key-down and key-up events, including the user's Geometry Dash controls: Up Arrow, F, N, and W.
- Mouse left/right/middle/X1/X2 button down/up events and vertical/horizontal wheel events.
- QPC elapsed milliseconds from monitor startup.
- A session-local device index (not a serial number or persistent hardware ID).
- Per-control intervals between successive key/button-down events: mean, median, p95, p99, standard deviation, minimum, and maximum.
- Per-key hold durations (key-down to key-up) with the same summary statistics.
- Repeated Windows key-down messages while a key remains held are ignored for press-interval counting.

## Build (Windows)
Requirements: Windows 10/11 and Microsoft Visual C++ Build Tools with the Desktop development with C++ workload.

1. Open **x64 Native Tools Command Prompt for VS**.
2. Change directory to this folder.
3. Compile:

```bat
cl /std:c++17 /EHsc /W4 input_monitor.cpp user32.lib
```

This produces `input_monitor.exe`.

## Run

```bat
input_monitor.exe
```

By default, it writes `input_events.csv` in the current directory. Or provide a CSV path:

```bat
input_monitor.exe C:\Users\YourName\Desktop\keyboard_trial1.csv
```

Test the keys you normally use (Up Arrow, F, N, and W), then return to the console and press Enter to stop. The CSV is flushed after each event.

## Keyboard baseline protocol
1. Save each trial to a distinct CSV filename (for example `keyboard_trial1.csv`, `keyboard_trial2.csv`, and `keyboard_trial3.csv`).
2. Test Up Arrow using comfortable, repeatable manual presses for 30–60 seconds.
3. Run separate trials for F and N spam, and W if useful for your 2-player setup. Do not combine different keys in one test unless the purpose is to test simultaneous input.
4. Keep the raw CSV files unchanged. Record keyboard model, connection type, USB port, and any keyboard software/settings.
5. Change only one condition at a time in later comparisons.

## Interpretation limits
- QPC timestamps when this process handles a Raw Input message, not the exact electrical switch transition.
- Windows scheduling and message-delivery delay can contribute to observed intervals.
- Hold duration is host-observed key-down to key-up time, not a direct measurement of switch travel or actuation.
- This logger does not timestamp Geometry Dash's own event handling.
- The device index distinguishes devices only within one run. Some keyboard firmware may present multiple physical keys through a shared device interface.
- The tool observes keys while it is running; it does not inject, suppress, replay, filter, or modify input.

## Safety and privacy
The utility only registers for Raw Input observation. It does not write persistent device identifiers or serial numbers to CSV. Review raw traces before publishing.
