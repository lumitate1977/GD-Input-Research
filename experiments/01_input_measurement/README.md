# Experiment 01 — Baseline input measurement

## Objective
Create a measurement-only baseline for physical mouse input timing on Windows before attempting custom hardware timestamping.

## Implemented tool
`tools/input_monitor/input_monitor.cpp` is a native Windows C++ Raw Input logger.

- Observes mouse button and wheel events using Windows Raw Input.
- Timestamps host observation with QueryPerformanceCounter (QPC).
- Writes raw events to CSV, including elapsed QPC ticks and milliseconds.
- Calculates mean, median, p95, p99, standard deviation, minimum, and maximum intervals between successive button-down events.
- Uses session-local device indices, not persistent hardware identifiers.
- Does not inject, block, replay, filter, delay, or otherwise alter inputs.

See [the tool README](../../tools/input_monitor/README.md) for build instructions and the manual test protocol.

## Initial test configuration
- OS: Windows (record exact version/build at test time).
- Mouse: Redragon M602A Griffin.
- User-reported polling setting: 1000 Hz (nominal; actual report timing not yet measured).
- Timestamp source: QPC.
- Test type: manual physical clicks only.

## Protocol
1. Record system/device configuration, USB port, polling setting, and test conditions.
2. Run a 30–60 second manual-click test.
3. Save the raw CSV without editing it.
4. Repeat at least three times under identical conditions.
5. Report event count, interval distribution, outliers, and limitations.
6. Change only one condition at a time for follow-up comparisons.
7. Do not feed measurements back into Geometry Dash or alter input timing.

## CSV columns
- `event_index`
- `qpc_elapsed_ticks`
- `qpc_elapsed_ms`
- `event` (down, up, wheel, hwheel)
- `button`
- `device_index` (session-local only)
- `wheel_delta`

Do not commit raw traces until reviewed. Avoid publishing persistent device identifiers or unrelated personal data.

## Status
Tool source is implemented and committed. It has not yet been compiled or executed on the user's Windows machine, so no successful build or measured result is claimed. Host-observed QPC timing is not physical switch-transition latency.
