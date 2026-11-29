# HID Mouse Report Monitor

Read-only Windows HID report timing experiment for the Redragon mouse in this project (VID:PID 04D9:FC38).

## Build and run

1. Open **x64 Native Tools Command Prompt for Visual Studio**.
2. Change to this folder.
3. Run:

```bat
build_and_run.bat
```

The program searches for a Generic Desktop / Mouse HID collection (Usage Page 0x01, Usage 0x02) matching VID:PID 04D9:FC38. It opens the first match for shared read and collects reports for 20 seconds. Move the mouse and click normally during the test.

Output: hid_mouse_reports.csv in this folder. Each row contains a QPC timestamp, elapsed time, interval since the previous completed read, and report bytes.

## Safety and interpretation

- Read-only: sends no output reports, feature reports, configuration changes, or synthetic input.
- Uses shared read access only. If that fails, it exits; it does not attempt exclusive access.
- Do not run another direct HID reader simultaneously.
- Intervals are between user-mode HID read completions observed by this process. They include Windows/HID driver delivery and thread scheduling.
- These are not USB bus timestamps, physical switch timestamps, hardware polling-rate certification, or end-to-end Geometry Dash latency measurements.
- A quiet mouse may produce fewer reports; move and click normally during the 20-second capture.
- This first version selects the first matching Generic Desktop Mouse collection. If multiple matching collections appear, preserve the console output and CSV for review.

## Dependencies

Windows SDK, MSVC C++ compiler, setupapi.lib, and hid.lib.
