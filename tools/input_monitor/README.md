# Windows Raw Input monitor

A measurement-only Windows C++ utility that records mouse events delivered through Windows Raw Input and timestamps their observation using QueryPerformanceCounter (QPC).

## What it records
- Left, right, middle, X1, and X2 button down/up events.
- Vertical and horizontal wheel events.
- QPC elapsed ticks and milliseconds from monitor startup.
- A session-local device index (not a serial number or persistent hardware ID).
- Intervals between successive button-down events: mean, median, p95, p99, standard deviation, minimum, and maximum.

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
input_monitor.exe C:\\Users\\YourName\\Desktop\\run1.csv
```

Click manually as usual, then return to the console and press Enter to stop. The CSV is flushed after each event.

## First baseline protocol
1. Set the Redragon M602A Griffin to its usual 1000 Hz setting; record the setting, USB port, Windows version, and background workload.
2. Start a fresh CSV run.
3. Perform comfortable manual left clicks for 30–60 seconds. Do not use an autoclicker, macro, scripted input, or repeated-input device feature.
4. Stop with Enter and keep the CSV unchanged.
5. Repeat at least three times under the same conditions.
6. Change only one condition at a time in later comparisons.

## Interpretation limits
- QPC timestamps when this process handles a Raw Input message, not the exact electrical/mechanical switch transition.
- Windows scheduling and message-delivery delay can contribute to observed intervals.
- A nominal 1000 Hz setting does not guarantee one report every 1.000 ms or establish click-to-host latency.
- The device index distinguishes devices only within one run.
- If multiple mice are connected, same-named buttons are pooled in the current summary; use only the test mouse for clean baseline runs.
- This version does not timestamp Geometry Dash's own event handling or provide hardware-origin timestamps.

## Safety and privacy
The utility only registers for Raw Input observation. It does not use input injection, suppress events, replay, filter, or modify timing. It does not write persistent device identifiers or serial numbers to CSV. Review raw traces before publishing.
