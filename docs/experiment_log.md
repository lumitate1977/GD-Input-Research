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
