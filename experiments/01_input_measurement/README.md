# Experiment 01 — Baseline input measurement

## Objective
Create a measurement-only baseline for physical mouse/keyboard input timing on Windows before attempting custom hardware timestamping.

## Questions
- What event can a normal Windows application observe?
- What timestamp source is used, and what are its resolution and stability?
- How much variation appears in host-observed event intervals?
- Can repeated runs produce similar distributions?

## Proposed setup
- Windows desktop.
- A simple Raw Input logger.
- QPC timestamps recorded as integer counter values and converted using QueryPerformanceFrequency.
- Device model, firmware, USB port/topology, polling configuration, OS build, and test conditions recorded alongside the data.

## Protocol
1. Record system and device configuration.
2. Run a short idle baseline.
3. Generate a repeatable series of manual clicks (no macro or automated clicker).
4. Save raw timestamps and metadata.
5. Repeat at least three times.
6. Report event count, interval distribution, outliers, and limitations.
7. Do not feed measurements back into Geometry Dash or alter input timing.

## Data format (suggested)
CSV columns:
- run_id
- event_index
- qpc_ticks
- qpc_frequency
- event_type
- device_identifier (if safely available)
- notes

Keep personally identifying device identifiers out of public data. Do not commit raw traces until reviewed.

## Status
Not implemented. This document is an experiment plan, not a claim of measured results.
