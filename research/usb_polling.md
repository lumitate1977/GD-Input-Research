# Research 02 — USB polling jitter optimization

## Research question
Does reducing variation in USB report timing provide a measurable improvement in input consistency, beyond simply selecting a higher advertised polling rate?

## Working hypothesis
Two devices with the same nominal polling rate may exhibit different report-interval distributions. Real-world timing can be affected by device firmware, USB host scheduling, controller topology, hubs, power management, and measurement method.

## What to measure
- Inter-arrival intervals of input reports where observable.
- Median, p95, p99, maximum, standard deviation, and outlier rate.
- Missed, duplicated, or coalesced observations (distinguish these carefully).
- Repeatability across ports, hubs, polling settings, and system load.
- CPU utilization and any measurement overhead.

## Important caveats
- Host-observed report arrival intervals are not a direct measurement of switch-to-report latency.
- A nominal 1000 Hz or 4000 Hz setting is not proof that every report arrives at exactly 1 ms or 0.25 ms.
- Windows event delivery can add variation after USB reception.
- Do not use registry tweaks or third-party utilities without documenting the change and having a reversible test plan.
- Do not optimize by altering or selectively delaying gameplay inputs.

## Initial experiment
Use a measurement-only logger and a fixed, repeatable physical input procedure. Compare the same device across direct motherboard ports and a known-good hub, if available. Repeat under idle and controlled CPU load. Keep game settings and device firmware fixed.

## Status
Planned. No measurements collected yet.
