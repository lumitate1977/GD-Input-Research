# HID Keyboard Report Monitor

Read-only Windows HID timing experiment for the user's Geometry Dash keyboard (VID:PID 320F:5000).

## Build and run

1. Open **x64 Native Tools Command Prompt for Visual Studio**.
2. Change to this folder.
3. Run:

```bat
build_and_run.bat
```

The program enumerates HID collections matching VID:PID 320F:5000 and filters for Generic Desktop / Keyboard (Usage Page 0x01, Usage 0x06). If Windows exposes more than one keyboard collection, it lists their device paths and asks you to select one. Choose the main keyboard collection, normally the path containing MI_01 / COL01 if that matches your Windows device listing. Do not guess if the listed paths differ; share the list first.

It captures for 20 seconds. During that time, tap **Up Arrow**, then **F**, **N**, and **W** individually, with short pauses between each key. Avoid holding multiple keys together for this first identification run.

Output: `hid_keyboard_reports.csv` in this folder. Each row includes report index, QPC timestamp, elapsed time, interval since the previous completed read, and raw report bytes.

## Safety and interpretation

- Read-only: sends no output reports, feature reports, configuration changes, or synthetic input.
- Opens the selected HID collection with shared read access. If it fails, the program exits; it does not attempt exclusive access.
- The program does not inject, suppress, remap, replay, filter, reorder, or delay keyboard input.
- Do not run another direct HID reader at the same time.
- Timestamps are when this process observes completed HID reads. They include Windows/HID stack delivery and thread scheduling.
- These are not USB bus timestamps, physical switch-transition timestamps, keyboard scan timestamps, or Geometry Dash event timestamps.
- The raw report format may be boot-protocol or NKRO/vendor-specific. This first capture records bytes without assuming a keycode layout. We will decode the reports only after inspecting the data and descriptor details.
- The capture is a short diagnostic, not a certified polling-rate or latency test.

## Dependencies

Windows SDK, MSVC C++ compiler, setupapi.lib, and hid.lib.
