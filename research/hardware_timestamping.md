# Research 01 — Hardware-origin click timestamping

## Research question
Can a mouse or keyboard record the time of the physical switch transition inside its own controller, then expose that timestamp so it can be correlated with host-side and game-side observations?

## Why investigate it
A Windows timestamp generally describes when software observes an input event. That is not necessarily the instant the physical switch changes state. Device-side instrumentation could help separate:
1. switch transition,
2. firmware detection/debounce,
3. USB report scheduling and delivery,
4. Windows event delivery,
5. game input handling.

This is initially a measurement question, not a proposal to backdate, reschedule, or otherwise alter game inputs.

## Hypothesis
A device with suitable firmware and a stable hardware timer may be able to timestamp a switch transition closer to the switch event than a host-only timestamp can. Whether that is useful depends on the switch scanning/debounce design, timer resolution, firmware latency, clock drift, and synchronization accuracy.

## Key technical problems
- **What exactly is timestamped?** Electrical contact closure, a debounced state change, a scan result, or a firmware event are not interchangeable.
- **Clock domains:** A device timer and Windows QueryPerformanceCounter (QPC) use different clocks. Offset and drift must be calibrated.
- **Resolution versus accuracy:** A high-resolution counter does not guarantee an accurate timestamp.
- **Debounce:** Firmware may intentionally wait before reporting a switch transition.
- **USB delivery:** A timestamp in a report may arrive later than the event it describes.
- **Correlation:** Each physical event needs an unambiguous sequence identifier so it can be matched to the corresponding ordinary input report.
- **Transparency:** No hidden filtering, click generation, replay, reordering, or timing changes.

## Possible implementation paths
1. **Existing device telemetry:** Determine whether any existing mouse/keyboard exposes event timestamps or firmware telemetry. Do not assume gaming mice expose this.
2. **Instrumentable open firmware/controller:** Investigate a development board or open firmware where a timer can be sampled at switch detection. Treat this as a separate research device, not a claim about commercial mice.
3. **External reference measurement:** If feasible, measure the switch electrical transition with a logic analyzer or microcontroller and compare it with device/host timestamps. This can validate the timestamp source independently.

## Measurement plan
For every trial, record:
- device model, firmware, polling configuration;
- switch type and actuation configuration;
- host OS/build and USB controller/port;
- device timestamp and sequence number, if available;
- host QPC timestamp at the earliest available observation point;
- Geometry Dash observation timestamp only if it can be instrumented transparently without changing gameplay;
- calibration method, clock offset/drift, timer resolution, and uncertainty.

Run repeated trials and report distributions (median, percentiles, jitter, outliers), not just averages.

## Success criteria
A reproducible, independently validated device-side timestamp with known uncertainty and a reliable mapping to host time. A lower latency or competitive advantage is not assumed.

## References to review
- Microsoft QueryPerformanceCounter: https://learn.microsoft.com/windows/win32/api/profileapi/nf-profileapi-queryperformancecounter
- Microsoft Raw Input: https://learn.microsoft.com/windows/win32/inputdev/raw-input
- USB-IF specifications and HID documentation: https://www.usb.org/documents

## Current status
Open research question. No prototype or performance claim has been validated.
