# Input monitor (planned)

A future Windows utility for observing and timestamping ordinary physical input events for research.

## Initial requirements
- Measurement only; no input injection or synthesis.
- Use Windows Raw Input for observation where appropriate.
- Timestamp observations with QueryPerformanceCounter.
- Record metadata and make timing units explicit.
- Avoid storing unnecessary device identifiers or personal data.
- Export CSV for analysis.
- Clearly document that host receipt time is not the physical switch-transition time.

## Not implemented yet
No executable or source code is included at this stage.
