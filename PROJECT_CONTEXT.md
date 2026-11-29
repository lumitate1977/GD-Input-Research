# Project Context — GD-Input-Research

## Purpose
Investigate new or underexplored ways to improve the precision, consistency, and understanding of human inputs in Geometry Dash, with the long-term ambition of finding a meaningful skill-ceiling advancement.

The project is not limited to ideas that are already approved by Pointercrate. New ideas may be researched and prototyped, but competitive eligibility must be evaluated independently and approval must never be assumed.

## Hard design boundaries
- Preserve the game's vanilla physics in the initial research and measurement work.
- Do not modify collision, movement, gravity, physics-step scheduling, or level behavior.
- Do not automate gameplay or generate, replay, macro, filter, reorder, or selectively delay player inputs.
- Maintain a transparent relationship between physical actions and ordinary game inputs.
- Start with measurement-only experiments. Any proposal to use timestamps to alter when a game input is applied is outside the initial scope and requires separate review.
- Record limitations, uncertainty, and negative results. Do not claim a competitive advantage without reproducible evidence.

## Research priority (user-selected)
1. Hardware-origin click timestamping.
2. USB polling jitter optimization.
3. Precision training through input analysis.
4. Switch activation optimization.
5. Input pipeline research.

## Current focus: #1 — hardware-origin click timestamping
Question: Can a device reliably timestamp the physical switch transition, and can that timestamp be correlated with Windows and Geometry Dash observations more accurately than host-side timestamps alone?

Important technical distinction:
- Physical switch transition: electrical/mechanical event at the switch.
- Device firmware observation: when the controller detects the transition.
- USB report: when the host receives a report containing the state change.
- Windows observation: when the application receives/processes the input event.
- Game observation: when Geometry Dash handles the input.

These are different events. A timestamp taken in device firmware is not automatically the true physical transition time; debounce, scan cadence, firmware scheduling, USB scheduling, and clock synchronization all matter.

## Planned first experiment
Build a measurement-only Windows prototype that logs host-side event timestamps and, if available, correlatable device-side timestamps. Establish clock offset, drift, resolution, and uncertainty. Do not feed timestamps back into Geometry Dash or change input timing.

## Test machine
- OS: Windows
- CPU: AMD Ryzen 7 5800X
- GPU: AMD Radeon RX 6600 8 GB
- RAM: 32 GB DDR4
- Input device: Redragon M602 wired RGB gaming mouse, marketed/listed as up to 7200 DPI with programmable buttons; user reports using 1000 Hz polling.

## Current mouse identification (updated 2026-11-28)
User supplied this product title/description:
"Redragon M602 Wired RGB Gaming Mouse 7200 DPI - Remapping Keys, Black; 9 Programmable Buttons, Professional Software, Vibing Backlit, Stable Lag-Free, Ergonomic Grip Body Comfort for Gamer Office."

### Best current identification
- The specifications strongly resemble the original Redragon M602 Griffin / M602A-RGB family.
- Redragon's official M602A-RGB page lists wired USB, up to 7200 DPI, RGB, programmable buttons, and polling-rate options of 125/250/500/1000 Hz.
- The user's earlier statement identifies 1000 Hz as the polling rate currently being used.
- This is not enough to prove the exact suffix, PCB, USB controller, firmware, switch part number, or sensor revision. Treat "M602A-RGB / Griffin family" as a likely match, not a verified hardware identity.
- Do not confuse it with the separate M602 Nemeanlion family or other M602-labelled revisions. Redragon's downloads page lists multiple distinct M602-family software packages.
- The seller/title's "9 programmable buttons" wording is recorded as supplied by the user; button-count descriptions vary across listings and should not be used to infer the internal hardware revision.
- No hardware timestamp telemetry, adjustable debounce setting, firmware access, or exact switch/controller identity has been established for this particular unit.

### Sources reviewed
- Redragon official M602A-RGB product specifications: https://redragon.com/products/redragon-m602a-rgb-wired-gaming-mice
- Redragon official software/download listing, showing distinct M602 variants: https://redragon.com/pages/software-download
- RTINGS M602 Griffin RGB Wired review: https://www.rtings.com/mouse/reviews/redragon/m602-griffin-rgb-wired
- A product database cross-reference for M602 Griffin: https://arkivo.dev/mice/redragon-m602-griffin

### Next identification step
If possible, read the exact model code from the underside label or original packaging (for example M602, M602A-RGB, M602A-BA, or another suffix). If there is no suffix, obtain the USB Hardware Ids (VID/PID) from Windows Device Manager. Do not assume a VID/PID from an online listing is correct for this physical unit.

### Research implications
- Use the mouse as the current 1 kHz baseline; nominal 1 kHz corresponds to a 1 ms report interval, not a guarantee of 1 ms switch-to-host latency.
- First build a host-side Raw Input + QueryPerformanceCounter (QPC) measurement logger. It can measure host-observed event timing, not the exact physical switch transition.
- Check whether the device exposes any legitimate telemetry before considering external instrumentation. Do not attempt firmware modification or input-path changes at this stage.
- Record the exact device identifier, firmware/software version if available, USB port/topology, and polling setting before collecting results.
- Any reported click-latency result from a review of a similarly named M602 must not be attributed to this exact unit until the hardware revision is matched.

## Roadmap
- [ ] Review existing device-side timestamping approaches and relevant HID/USB capabilities.
- [ ] Identify candidate devices/controllers that expose firmware-level timestamps or can be safely instrumented.
- [ ] Define clock synchronization and calibration method.
- [ ] Build a host-side Raw Input/QPC logger.
- [ ] Validate repeatability using a controlled electrical/optical reference if feasible.
- [ ] Compare device timestamp, USB/host receipt, and game-observed timing.
- [ ] Publish methodology, uncertainty, and results, including null results.
- [ ] Only after evidence exists, assess whether the method could be submitted to Pointercrate for review.

## Repository structure
- `research/`: background, references, hypotheses.
- `experiments/`: protocols and measured results.
- `tools/`: measurement and analysis utilities.
- `data/`: data-handling guidance; avoid committing personal/raw traces by default.
- `docs/`: discoveries and chronological experiment log.

## Confirmed mouse model (2026-11-28)
The user confirmed the mouse as **Redragon M602A Griffin**. This matches Redragon's official product listing named **M602A-RGB**.

- Working model identification: Redragon M602A Griffin / M602A-RGB.
- Official specifications: wired USB, up to 7200 DPI, RGB, 9 programmable buttons (including rapid-fire), and polling-rate options of 125/250/500/1000 Hz.
- User reports using 1000 Hz. This is the nominal selected setting, not a measurement of actual USB report intervals or switch-to-host latency.
- Exact internal PCB, USB controller, firmware revision, sensor revision, and switch part number remain unknown.
- Do not confuse this wired M602A Griffin with other M602-labelled products such as M602-KS wireless or Nemeanlion variants.

### Published latency reference — not a measurement of the user's unit
A product database citing the RTINGS test reports 23.1 ms click latency for its tested M602 Griffin at 1000 Hz with the review's lowest-latency settings. This is a reason to measure the user's actual mouse, not a result that can be attributed to it. Test-unit revision, firmware, settings, and methodology may differ. No documented adjustable debounce setting or manufacturer absolute click-latency claim was found in the reviewed database.

### Sources
- Official Redragon M602A-RGB specifications: https://redragon.com/products/redragon-m602a-rgb-wired-gaming-mice
- Redragon M602 product/variant listing: https://www.redragonzone.com/detail.html?id=1224
- RTINGS M602 Griffin review: https://www.rtings.com/mouse/reviews/redragon/m602-griffin-rgb-wired
- M602 Griffin specification/measurement cross-reference: https://arkivo.dev/mice/redragon-m602-griffin

## Status (2026-11-28)
An initial Windows Raw Input/QPC measurement utility is implemented in `tools/input_monitor/` but has not yet been built or tested on the user's machine. No hardware-origin timestamping, demonstrated latency improvement, or Pointercrate approval exists yet.


## Measurement tool implemented (2026-11-28)
A first measurement-only Windows utility has been added at `tools/input_monitor/input_monitor.cpp`.

- Native C++ / Win32 application using Windows Raw Input to observe mouse button and wheel events.
- Uses QueryPerformanceCounter (QPC) and records elapsed ticks plus milliseconds from startup.
- Logs left/right/middle/X1/X2 down/up events and vertical/horizontal wheel events to CSV.
- Assigns session-local device indices; it does not write persistent device identifiers or serial numbers.
- Prints intervals between successive button-down events by button name: mean, median, p95, p99, standard deviation, minimum, and maximum.
- Build instructions and manual test protocol are in `tools/input_monitor/README.md`.
- Strictly observational: no input injection, suppression, replay, filtering, delay, or gameplay modification.
- Important limitation: QPC marks when this application handles a Raw Input event. It is not a direct timestamp of the physical switch transition, USB electrical arrival, or Geometry Dash event handling.
- The current summary pools same-named buttons across multiple connected mice. Use only the test mouse during baseline runs.
- Source is committed, but it has not yet been compiled or run on the user's Windows machine. No measurements or performance advantage are claimed.

### Immediate next steps
1. Build on Windows using the MSVC command in the tool README.
2. Run three 30–60 second manual-click trials with the M602A Griffin at its usual 1000 Hz setting.
3. Keep each raw CSV and record the USB port, Windows build, and test conditions.
4. Review interval distributions before testing alternative ports or controlled system load.
5. Only after host-side baselines are repeatable, investigate an independent physical-switch reference or legitimate device-side telemetry.


## Keyboard measurement update (2026-11-28)
The user plays Geometry Dash primarily with **Up Arrow**, uses **F** and **N** for spam, and uses **W** for 2-player mode. The first compiled monitor was mouse-only, so the initial three saved trials measured mouse clicks and are not representative of the user's primary GD inputs. One additional mouse trial was not saved.

The Raw Input monitor source has now been updated to observe both keyboard and mouse:
- Records keyboard key-down and key-up events, including Up Arrow, F, N, W, Space, and other keys by virtual-key code.
- Continues to record mouse buttons and wheel events.
- Reports press-to-press intervals separately for each control.
- Reports key hold durations (host-observed key-down to key-up) separately for each key.
- Ignores repeated key-down messages while a key is already held so OS key-repeat does not inflate physical press counts.
- CSV schema is now `event_index,qpc_elapsed_ms,event,control,device_index,wheel_delta`.
- The source has been updated in GitHub, but the user's locally compiled executable is still the earlier mouse-only build. The user must download the updated source and recompile before keyboard trials.
- QPC values remain application-handling timestamps, not physical switch-transition or Geometry Dash handling timestamps.

Next steps: user should replace the local `input_monitor.cpp` with the updated repository version, recompile using the existing MSVC command, then run separate saved trials for Up Arrow, F, and N. Test W separately when measuring 2-player input. Save each run under a distinct CSV filename to avoid overwriting.
