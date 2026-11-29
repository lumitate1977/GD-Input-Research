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
- Input device: not yet specified; ask for exact mouse/keyboard model before hardware-specific design.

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

## Status (2026-11-28)
Planning and literature review only. No hardware prototype, measurement tool, demonstrated latency improvement, or Pointercrate approval exists yet.


## User's current mouse (reported 2026-11-28)
- Brand/model family: Redragon M602 Gaming Mouse.
- User reports 1000 Hz polling rate.
- Exact suffix/revision is not yet confirmed. Redragon has multiple distinct M602-family variants (including M602A-RGB, M602-STD, M602-1/Nemeanlion 2, M602-KS and others); do not assume their internals or firmware are interchangeable.
- Next step: ask the user to read the exact model suffix from the underside label or packaging. If necessary, obtain Windows USB hardware IDs from Device Manager (Hardware Ids, VID/PID) to identify the USB device revision.
- Research implication: treat this as a 1 kHz baseline device. The nominal interval is 1 ms, but actual report timing and physical switch-to-host latency must be measured; polling rate alone does not establish click latency or jitter.
