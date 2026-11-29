# GD Input Research

Research project exploring legitimate ways to raise the Geometry Dash skill ceiling through better input measurement, hardware, and human performance — without changing vanilla gameplay physics or automating gameplay.

## Goals

- Investigate new and underexplored technologies that could improve the precision, consistency, or measurability of physical player inputs.
- Prioritize reproducible experiments over assumptions and marketing claims.
- Preserve one physical action → one ordinary game input. No macros, bots, generated clicks, selective input manipulation, or gameplay automation.
- Keep the vanilla physics simulation unchanged in the initial research phase.
- Evaluate competitive-record implications separately. Nothing in this repository should be assumed Pointercrate-approved; seek clarification/approval before using experimental methods for submitted records.

## Research priority

1. **Hardware-origin click timestamping** — determine whether a device can timestamp the physical switch event and correlate it with host/game receipt time.
2. **USB polling jitter optimization** — measure report intervals and jitter, not just advertised polling rate.
3. **Precision training through input analysis** — quantify human timing consistency and provide feedback without assisting gameplay.
4. **Switch activation optimization** — compare switch technologies and actuation characteristics.
5. **Input pipeline research** — map and measure the path from device to Windows to Geometry Dash, without changing gameplay timing or physics.

## First project: hardware-origin timestamps

The first milestone is a measurement-only prototype. Record a hardware-side timestamp (if available), a host-side timestamp, and a game-observed timestamp for the same physical click. Establish clock synchronization and measurement uncertainty before claiming any advantage.

A device timestamp is not automatically comparable to Windows QPC: clock domains must be synchronized or calibrated, and the timestamp must represent the actual switch transition rather than a later firmware event.

## Planned repository layout

```text
research/       Background research and technical hypotheses
experiments/    Reproducible experiment plans and results
tools/          Measurement and analysis utilities
data/           Data documentation (avoid committing personal/raw data)
docs/           Discoveries, experiment log, and rules/eligibility notes
PROJECT_CONTEXT.md
```

## Status

An initial Windows Raw Input/QPC measurement utility is implemented in `tools/input_monitor/` but has not yet been built or tested on the user's machine. No hardware-origin timestamps, competitive advantage, or Pointercrate approval have been demonstrated. See [PROJECT_CONTEXT.md](PROJECT_CONTEXT.md) and the experiment notes for the current status.

## Safety and integrity

This project is for measurement and research. Do not use it to automate play, generate or replay inputs, alter collision or movement, change physics scheduling, or silently modify the timing of submitted gameplay. Document all software, firmware, device, OS, and game versions used in experiments.
