# Experiment log

Chronological record of research and experiments.

## 2026-11-28 — Project initialized
- Created repository structure and documented the research roadmap.
- Priority order confirmed by the user: (1) hardware-origin click timestamping, (2) USB polling jitter optimization, (3) precision training through input analysis, (4) switch activation optimization, (5) input pipeline research.
- Initial scope is measurement-only and preserves vanilla physics.
- No prototype, measurements, or Pointercrate approval claimed.

## 2026-11-28 — Mouse model details supplied
- User identified their mouse as a Redragon M602 wired RGB gaming mouse, 7200 DPI, with remappable/programable buttons; the supplied product title states 9 programmable buttons.
- User previously reported using a 1000 Hz polling rate.
- Compared the supplied specifications with Redragon's official M602A-RGB listing. The original M602 Griffin / M602A-RGB family is the strongest current match, but the exact suffix/revision remains unverified.
- Confirmed that Redragon lists multiple distinct M602-family variants and separate software packages; do not assume their internals are interchangeable.
- Updated PROJECT_CONTEXT.md with the identification confidence, source links, known/unknown hardware details, and next verification step.
- No measurements were collected; no device-side timestamping or latency advantage is established.
- Next step: confirm the underside model code or USB VID/PID, then begin a measurement-only Windows Raw Input/QPC logger.

## 2026-11-28 — Mouse model confirmed
- User confirmed the mouse as **Redragon M602A Griffin**.
- Matched it to Redragon's official **M602A-RGB** product listing.
- Official specifications list wired USB, up to 7200 DPI, RGB, 9 programmable buttons (including rapid-fire), and selectable polling rates of 125/250/500/1000 Hz.
- User reports using 1000 Hz; this is the nominal setting, not an independently measured report interval.
- Recorded the confirmed model family and technical caveats in PROJECT_CONTEXT.md. Internal controller, PCB, firmware, and switch part number remain unknown.
- A published M602 Griffin review/database reference reports 23.1 ms click latency for its tested unit at 1000 Hz. This is not a measurement of the user's mouse and must not be generalized to it.
- No measurements were collected; no device-side timestamping or latency advantage is established.
- Next step: implement a measurement-only Windows Raw Input/QueryPerformanceCounter logger, then collect repeated manual-click timing distributions.

## Log template
### YYYY-MM-DD — Experiment name
- **Goal:**
- **Hardware/software:**
- **Procedure:**
- **Data location:**
- **Results:**
- **Unexpected issues:**
- **Conclusion:**
- **Next step:**


## 2026-11-28 — First Windows measurement tool implemented
- Added `tools/input_monitor/input_monitor.cpp`, a native Win32 C++ utility using Raw Input and QueryPerformanceCounter.
- Records mouse button down/up and wheel events to CSV with QPC elapsed ticks and milliseconds.
- Prints successive button-down interval statistics: mean, median, p95, p99, standard deviation, minimum, and maximum.
- Uses session-local device indices; no persistent device serial/identifier is written.
- Updated the tool README with MSVC build instructions, a manual test procedure, interpretation limits, and privacy/safety notes.
- Updated Experiment 01 with the implementation and repeatable baseline protocol.
- Safety boundary maintained: no input injection, suppression, replay, filtering, delay, or gameplay modification.
- Limitation: timestamps represent when the logger handles Raw Input messages, not physical switch-transition time or Geometry Dash event handling. The summary pools same-named buttons across devices, so use only the test mouse during baseline runs.
- Status: source committed, but not yet compiled or executed on the user's Windows machine. No measurements or advantage claimed.
- Next step: build on Windows, run at least three 30–60 second manual-click trials, and review the CSV/statistics.
