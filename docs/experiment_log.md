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
## 2026-11-28 — Keyboard Raw Input timing trials and USB topology mapping
- User rebuilt and successfully ran the updated Raw Input keyboard monitor.
- Saved local files: `keyboard_up_trial1.csv`, `keyboard_up_trial2.csv`, and `keyboard_up_fast.csv`. Raw CSVs remain local and were not uploaded.
- Trial 1 contained mixed F, N, Up Arrow, and W activity, plus one incidental E/VK_69 event; not suitable as a clean Up Arrow baseline. Per-key medians: F 161.017 ms, N 167.954 ms, Up 169.918 ms, W 168.015 ms. Multi-second pauses inflated Up/W means.
- Trial 2 was controlled normal Up Arrow tapping: 105 intervals, median 123.048 ms, p95 133.051 ms, standard deviation 7.75722 ms; 106 holds, median 48.9835 ms.
- Fast trial was controlled faster Up Arrow tapping: 94 intervals, median 113.037 ms, p95 124.953 ms, standard deviation 7.75909 ms; 95 holds, median 54.9857 ms. Median interval was about 8.1% shorter than normal trial. These are host-observed Raw Input/QPC timings, not switch, USB packet, or game-event timings.
- PowerShell identified keyboard VID/PID as `VID_320F&PID_5000`, main keyboard HID interface `MI_01&COL01`, and another keyboard-class interface `MI_00`. Mouse VID/PID is `VID_04D9&PID_FC38`. The third HID entry must not be called headphones without evidence.
- Keyboard composite device parent chain: root hub `USB\ROOT_HUB30\5&310F9C93&0&0` → PCI parent `VEN_1022&DEV_149C`, identified by Windows as AMD USB 3.10 eXtensible Host Controller - 1.10 (Microsoft).
- Mouse composite device parent: root hub `USB\ROOT_HUB30\5&3335101&0&0` → PCI parent hardware ID `VEN_1022&DEV_43EE`. A wildcard query returned two DEV_43EE controller instances; exact instance mapping still needs verification.
- This establishes different root-hub instances and different PCI hardware IDs for keyboard and mouse, but not yet the precise mouse host-controller instance, USB negotiated speed, endpoint polling interval, or actual USB jitter.
- Next: inspect the keyboard in USBTreeView; record negotiated speed and interrupt endpoint descriptors including `bInterval`. Do not equate descriptor interval with measured packet timing.


## 2026-11-28 — Automated USB inspection run and topology confirmation
- User ran `GD_USB_Inspector.ps1` successfully and pasted the complete text report.
- Confirmed keyboard composite device `VID_320F&PID_5000` is attached through root hub instance `USB\\ROOT_HUB30\\5&310F9C93&0&0` to exact AMD host-controller instance `PCI\\VEN_1022&DEV_149C&SUBSYS_7B861462&REV_00\\4&8F327EB&0&0341` (PCI parent port hardware ID `DEV_1484`).
- Confirmed mouse composite device `VID_04D9&PID_FC38` is attached through root hub instance `USB\\ROOT_HUB30\\5&3335101&0&0` to exact AMD host-controller instance `PCI\\VEN_1022&DEV_43EE&SUBSYS_11421B21&REV_00\\4&2838272&0&000A` (PCI parent port hardware ID `DEV_1483`).
- Both are reported under separate USB 3.0 root-hub instances and separate AMD host-controller instances. This is a Windows PnP topology observation; it does not prove separate physical silicon, independent internal resources, or a performance benefit.
- The report successfully resolves the previously ambiguous DEV_43EE instance for the mouse.
- The report does not expose negotiated USB speed, endpoint descriptors, transfer type, max packet size, or `bInterval`. It does not measure USB packet timing/jitter, physical switch timing, or game latency.
- Multiple HID entries are interfaces/functions of each composite device, not additional physical devices.
- Next: obtain the keyboard's USB configuration/interface/endpoint descriptors with USBTreeView or a dedicated descriptor-query utility; interpret `bInterval` as a configured service interval, not measured packet timing.


## 2026-11-29 — USB Inspector v2 MSVC build-error correction
- User attempted to compile the initial native USB Inspector v2 and reported missing IOCTL macro definitions, a speed-field enum conversion error, and a zero-length-array-related compile error.
- Updated `tools/usb_inspector_v2/usb_inspector_v2.cpp` in GitHub commit `7652b91c6be0e002410c845edb85f4b40e26f0b5`.
- Added `winioctl.h`; handled the SDK speed field as a byte; allocated connection information with room for the variable-length pipe list; and parsed interface/endpoint descriptor fields by standard descriptor byte offsets.
- Validation status: source correction is committed, but no successful MSVC build or runtime report has yet been confirmed. Do not treat v2 as working until the user rebuilds and supplies output.
- Next step: user should pull/download the latest repository version and rerun `build_and_run.bat` from the x64 Native Tools Command Prompt for Visual Studio. If errors remain, capture the complete new compiler output.


## 2026-11-29 — USB Inspector v2 linker correction
- User reported unresolved external symbol `GUID_DEVINTERFACE_USB_HUB` during linking.
- Added `usbiodef.lib` to the source pragma-link directive and the batch build command.
- Commits: source `3779ec29acdaa7f326e9e60851f4c90f355f614c`; build script `434a7283ef0d2661db176af649d11c03a2d44412`.
- Validation remains pending: the user must rerun `build_and_run.bat` and share either the new compiler/linker output or generated report.


## 2026-11-29 — USB Inspector v2 repeated GUID linker failure
- User reported `GUID_DEVINTERFACE_USB_HUB` remained unresolved after adding `usbiodef.lib`.
- Changed the source to include `initguid.h` immediately before `usbiodef.h`, defining the GUID in the program's translation unit.
- Removed `usbiodef.lib` from the batch link command; `setupapi.lib` remains.
- Build/runtime validation is pending. Both the source and batch file must be replaced locally before rebuilding.


## 2026-11-29 — USB Inspector v2 first report and speed-label bug
- User successfully built and ran USB Inspector v2; it examined two hubs and identified both research devices.
- First report showed mouse and keyboard as Low Speed (1.5 Mbps). Mouse interrupt endpoints reported max packet sizes 8 bytes and bInterval values 1, 2, and 4. Keyboard interrupt endpoints reported max packet sizes 64 bytes and bInterval 1 for both interfaces.
- The keyboard's 64-byte interrupt endpoints are inconsistent with USB Low-Speed limits (8-byte maximum for low-speed interrupt endpoints). This prompted source review rather than accepting the printed speed.
- Found an off-by-one mapping bug in `speedName()`: Windows SDK `USB_DEVICE_SPEED` enum values are zero-based (0 Low, 1 Full, 2 High, 3 SuperSpeed, 4 SuperSpeedPlus), but the source treated them as one-based.
- Corrected the speed labels and added the raw numeric speed value to the report. Source commit: `b826af3cc0c37a1cdd6bd893e097c46e64799609`.
- Likely interpretation of the first report: displayed Low corresponds to raw value 1, which should be Full Speed (12 Mbps). This remains provisional because the old report omitted the raw value; rerun the corrected program to confirm.
- For Full-Speed interrupt endpoints, descriptor bInterval values 1, 2, and 4 correspond to nominal 1 ms, 2 ms, and 4 ms frame intervals. These are descriptor intervals, not measured report timing or jitter.
- Next: user downloads the corrected `usb_inspector_v2.cpp`, rebuilds/runs, and shares the new report. Then compare the raw speed values and endpoint descriptors.

## 2026-11-29 — USB Inspector v2 successful build and descriptor report
- User confirmed the updated local source contained the `raw=` output, deleted the old generated executable/object, and successfully rebuilt and ran USB Inspector v2.
- Fresh report generated 2026-11-29 16:17:18. It examined two accessible hub interfaces, two connected ports, and matched both known devices.
- Mouse `VID_04D9:PID_FC38`: speed raw value 1 = **Full Speed (12 Mbps)**; 3 interfaces; interrupt IN endpoints `0x81` maxPacket 8 / `bInterval=1`, `0x82` maxPacket 8 / `bInterval=2`, and `0x83` maxPacket 8 / `bInterval=4`.
- Keyboard `VID_320F:PID_5000`: speed raw value 1 = **Full Speed (12 Mbps)**; 2 interfaces; interrupt IN endpoints `0x81` and `0x82`, each maxPacket 64 / `bInterval=1`.
- Both devices report `bcdUSB=0x0200`. This descriptor version field does not override the negotiated connection speed field.
- The corrected zero-based Windows USB speed mapping is now validated against a fresh runtime report. The earlier Low Speed labels were a source-code enum bug, not actual evidence of Low-Speed operation.
- At Full Speed, interrupt `bInterval` is in 1 ms frames: the mouse endpoints specify nominal 1/2/4 ms service intervals; the keyboard endpoints specify 1 ms. These descriptor values are not measured packet-arrival intervals, actual polling rates, USB jitter, switch-to-host latency, or game latency.
- Conclusion: USB Inspector v2 successfully builds/runs and reports Full-Speed operation for both peripherals. Keyboard 64-byte interrupt endpoints are valid at Full Speed; the earlier apparent contradiction is resolved.
- Next: retain these as static descriptor baselines. Investigate a measurement-only method for actual HID report-arrival timing and jitter; do not treat `bInterval` as observed cadence or claim a performance benefit.



## 2026-11-29 — HID mouse report timing monitor added
- USB Inspector v2's successful descriptor report identifies mouse interface 0 as HID Boot Mouse (class 0x03, subclass 0x01, protocol 0x02), with interrupt IN endpoint 0x81 and bInterval=1. Interface 1 is Boot Keyboard (protocol 0x01); interface 2 is an additional HID interface.
- Added tools/hid_mouse_report_monitor/hid_mouse_report_monitor.cpp, build_and_run.bat, and README.md.
- The utility enumerates HID collections for VID:PID 04D9:FC38 and selects a Generic Desktop Mouse collection (Usage Page 0x01, Usage 0x02). It uses shared read access and overlapped HID reads, timestamping observed completions with QueryPerformanceCounter for a 20-second capture.
- CSV output includes report index, QPC ticks, elapsed microseconds, interval between completed reads, and report bytes.
- The utility is observational only: no output/feature reports, device configuration changes, or synthetic inputs. It does not attempt exclusive access if shared read fails.
- Critical limitation: timestamps mark when the user-mode process observes completed HID reads. They include Windows/HID stack delivery and scheduling, and are not USB bus packet timestamps, physical switch-transition timestamps, or Geometry Dash event timestamps.
- Status: files committed to GitHub; user has not yet built or run this tool. No report timing results or performance advantage claimed.
- Next: user downloads the new tool folder, builds from an x64 Native Tools Command Prompt, performs a 20-second normal movement/click capture, and shares the console output and CSV for review.


## 2026-11-29 — Keyboard HID report timing monitor added
- User clarified that Geometry Dash input is from the keyboard, not the mouse. The mouse-specific HID monitor is not relevant to the user's primary gameplay input; it remains in the repository but is not the next experiment to run.
- Added tools/hid_keyboard_report_monitor/hid_keyboard_report_monitor.cpp, build_and_run.bat, and README.md.
- The utility enumerates HID collections for VID:PID 320F:5000 and filters for Generic Desktop / Keyboard usage (Usage Page 0x01, Usage 0x06).
- If multiple keyboard collections are exposed, the program lists their paths and asks the user to select one. The known Windows keyboard interface was MI_01/COL01; the selected collection should be checked against that interface rather than chosen blindly.
- It uses shared read access and overlapped HID reads, timestamping observed completions with QueryPerformanceCounter for a 20-second capture. CSV output includes report index, QPC ticks, elapsed microseconds, inter-completion interval, and raw report bytes.
- Initial capture protocol: tap Up Arrow, F, N, and W individually with short pauses. Do not press multiple keys simultaneously for this first identification run. Raw reports are recorded without assuming a boot/NKRO/vendor report layout.
- The utility is observational only: no output/feature reports, device configuration changes, or synthetic inputs. It does not attempt exclusive access if shared read fails.
- Critical limitation: timestamps mark when the user-mode process observes completed HID reads. They include Windows/HID stack delivery and scheduling, and are not USB bus packet timestamps, physical switch-transition timestamps, keyboard scan timestamps, or Geometry Dash event timestamps.
- Status: files committed to GitHub; user has not yet built or run this keyboard tool. No report timing results or performance advantage claimed.
- Next: user downloads the new tool folder, builds from an x64 Native Tools Command Prompt, runs a 20-second capture with Up Arrow/F/N/W tested separately, and shares the console output and CSV for review.
