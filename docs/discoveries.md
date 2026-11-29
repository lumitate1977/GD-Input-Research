# Discoveries and conclusions

Only add findings supported by reproducible evidence. Clearly label hypotheses, observations, and conclusions.

## Current state
No validated discovery yet.

## Findings template
### [Date] — [Short title]
- **Question:**
- **Method:**
- **Configuration:**
- **Observation:**
- **Uncertainty / limitations:**
- **Reproducibility:**
- **Conclusion:**
- **Next step:**
## 2026-11-28 — Preliminary keyboard timing baseline (observation, not validated discovery)
- **Question:** What host-observed Up Arrow timing does the user produce during manual tapping?
- **Method:** Windows Raw Input monitor with QueryPerformanceCounter timestamps; one normal-pace trial and one faster-pace trial.
- **Configuration:** User's Windows PC; keyboard identified in Windows as VID_320F / PID_5000; exact keyboard model/revision not yet verified.
- **Observation:** Normal trial median press interval 123.048 ms (105 intervals); faster trial median 113.037 ms (94 intervals). Median hold durations were 48.9835 ms and 54.9857 ms, respectively.
- **Uncertainty / limitations:** Timestamps indicate when the logger handled Raw Input messages. They do not measure physical switch transitions, USB packet timing, keyboard scan cadence, or Geometry Dash event handling. Only one trial per condition so far; user pacing and Windows scheduling can affect results.
- **Reproducibility:** Raw CSV files are saved locally as `keyboard_up_trial2.csv` and `keyboard_up_fast.csv`, not committed to the repository.
- **Conclusion:** Preliminary baseline only. Faster trial median interval was about 8.1% shorter; insufficient to claim a stable personal maximum or hardware performance characteristic.
- **Next step:** Repeat controlled trials if needed, then inspect USB descriptors in USBTreeView. Keep descriptor-reported polling interval separate from measured packet timing.
