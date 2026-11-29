# Research 05 — Windows input pipeline (measurement only)

This is priority #5 in the user's roadmap. It is deliberately later than hardware timestamping, USB jitter, human-performance analysis, and switch comparisons.

## Research question
Where does timing variation arise between a physical input device, USB/HID delivery, Windows input APIs, and Geometry Dash's input handling?

## Candidate observation points
- Device-side timestamp, if available.
- Windows Raw Input event receipt.
- QPC timestamp taken by the measurement application.
- Game-observed event, only through a transparent diagnostic method that does not alter gameplay.

## Microsoft documentation
- Raw Input overview: https://learn.microsoft.com/windows/win32/inputdev/raw-input
- QueryPerformanceCounter: https://learn.microsoft.com/windows/win32/api/profileapi/nf-profileapi-queryperformancecounter
- High-resolution waitable timers (background only; not a method for scheduling or delaying gameplay inputs): https://learn.microsoft.com/windows/win32/api/synchapi/nf-synchapi-createwaitabletimerexw

## Boundaries
This work maps and measures the pipeline. It does not replace the game's input path, inject events, change event ordering, synthesize clicks, or schedule clicks at chosen physics times. Any proposal that changes how or when Geometry Dash applies an input is outside this project's initial scope and needs separate technical and competitive review.

## Status
Planned; do not infer that an alternative input path is inherently faster or fairer.
