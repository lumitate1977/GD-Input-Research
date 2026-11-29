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
## Keyboard timing and USB topology update (2026-11-28, current session)

### Raw Input keyboard trials
The user successfully rebuilt and ran the keyboard-enabled monitor. Raw CSV files were saved locally in the input_monitor folder; they have not been uploaded to GitHub.

- `keyboard_up_trial1.csv`: mixed-key activity (F, N, Up Arrow, W, plus one incidental VK_69/E event), so it is not a clean Up Arrow baseline.
  - F: 22 intervals, median 161.017 ms; 23 holds, median 56.0163 ms.
  - N: 23 intervals, median 167.954 ms; 24 holds, median 46.9851 ms.
  - Up Arrow: 29 intervals, median 169.918 ms; 30 holds, median 47.0454 ms. Mean interval 356.37 ms is distorted by several multi-second pauses.
  - W: 27 intervals, median 168.015 ms; 28 holds, median 55.043 ms. Mean interval 375.104 ms is similarly distorted by multi-second pauses.
- `keyboard_up_trial2.csv`: controlled Up Arrow tapping at normal pace.
  - 105 intervals; mean 126.732 ms; median 123.048 ms; p95 133.051 ms; p99 150.599 ms; standard deviation 7.75722 ms; min 104.003 ms; max 151.012 ms.
  - 106 holds; mean 51.6018 ms; median 48.9835 ms; p95 66.4065 ms; p99 67.0066 ms; standard deviation 7.18655 ms.
  - Median interval corresponds to about 8.13 host-observed presses/second.
- `keyboard_up_fast.csv`: controlled faster Up Arrow tapping.
  - 94 intervals; mean 113.48 ms; median 113.037 ms; p95 124.953 ms; p99 125.55 ms; standard deviation 7.75909 ms; min 93.9773 ms; max 132.008 ms.
  - 95 holds; mean 53.0945 ms; median 54.9857 ms; p95 64.9991 ms; p99 67.0512 ms; standard deviation 6.12764 ms.
  - Median interval corresponds to about 8.85 host-observed presses/second, approximately 8.1% faster than the normal trial's median interval.
- Interpretation: these are application-side QPC observations of Raw Input message handling. They do not directly measure electrical switch transitions, USB packet arrival times, keyboard scan rate, or Geometry Dash event handling. The faster trial is a short manual sample, not a maximum-performance or repeatability claim.

### Windows USB device identification and topology
PowerShell `Get-PnpDevice -PresentOnly` output identified:
- Keyboard composite USB device: `USB\VID_320F&PID_5000\6&249C7F1&0&2`.
- Main keyboard HID interface: `HID\VID_320F&PID_5000&MI_01&COL01\8&44D995F&0&0000`.
- Additional keyboard-class interface: `HID\VID_320F&PID_5000&MI_00\8&2824D721&0&0000`. Treat it as another interface of the same VID/PID composite device unless further evidence distinguishes it; do not assume it is headphones.
- Mouse composite USB device: `USB\VID_04D9&PID_FC38\6&2D7ADCD3&0&14`.
- Mouse HID mouse interface: `HID\VID_04D9&PID_FC38&MI_00\8&631C46D&0&0000`.
- User's headphones have not been identified in this listing; do not label any listed interface as headphones without evidence.
- Keyboard composite device parent chain: USB Root Hub `USB\ROOT_HUB30\5&310F9C93&0&0`, whose parent PCI device was `PCI\VEN_1022&DEV_149C&SUBSYS_7B861462&REV_00\4&8F327EB&0&0341`. Windows identifies it as **AMD USB 3.10 eXtensible Host Controller - 1.10 (Microsoft)**.
- Mouse composite device parent is USB Root Hub `USB\ROOT_HUB30\5&3335101&0&0`, whose parent PCI ID begins `PCI\VEN_1022&DEV_43EE&SUBSYS_11421B21&REV_00`.
- A wildcard query for `PCI\VEN_1022&DEV_43EE*` returned two controller instances with the same hardware ID but different instance paths. Do not assume which instance owns the mouse without matching the exact parent instance ID. The keyboard and mouse were observed under different root-hub instance IDs and different PCI hardware IDs (149C vs 43EE), but validate the exact host-controller instance mapping before drawing stronger conclusions.
- Device Manager's generic "USB Gaming Mouse" / "USB Input Device" descriptions were misleading. Use full instance IDs and parent relationships rather than friendly names.
- The PowerShell command `Get-PnpDevice -PresentOnly -InstanceId 'USB\VID_320F&PID_5000'` failed because it used a partial instance ID. Using the full composite device instance ID succeeded.
- No USBTreeView descriptor inspection has been done yet. No endpoint `bInterval`, negotiated bus speed, actual polling interval, USB jitter, or report latency has been measured.

### Immediate next step
Use USB Device Tree Viewer (USBTreeView) to inspect the keyboard's exact USB device node and descriptors. Record negotiated device speed, interface/endpoint descriptors, interrupt IN endpoint(s), and `bInterval`. Explain that descriptor interval is a configured polling interval/maximum service interval, not a direct measurement of observed packet timing or end-to-end latency. Avoid recommending port changes until topology and a repeatable measurement protocol are established.


## Automated USB inspection utility (2026-11-28)
A read-only PowerShell helper has been added at `tools/usb_inspector/GD_USB_Inspector.ps1`.

- Enumerates present USB/HID Plug-and-Play devices.
- Highlights the currently identified keyboard VID/PID `VID_320F&PID_5000` and mouse VID/PID `VID_04D9&PID_FC38`.
- Collects selected PnP properties, parent chains, USB host-controller entries, and exports both a timestamped text report and CSV inventory into `usb_inspector_output` beside the script.
- Does not change device settings, drivers, input behavior, or registry values.
- Important limitation: Windows PnP properties do not consistently expose endpoint descriptors or `bInterval`; this first version does not retrieve USB endpoint descriptors. It therefore does not replace USBTreeView for endpoint transfer type / `bInterval`, and does not measure actual USB packet timing, polling jitter, switch timing, or game latency.
- The utility has been added to GitHub but has not yet been run on the user's PC. Validate its output before relying on it.
- User-facing standalone copy was also generated as `GD_USB_Inspector.ps1`.

### How to run
Right-click the script and choose **Run with PowerShell**, or open PowerShell in the script's folder and run:
`powershell -NoProfile -ExecutionPolicy Bypass -File .\GD_USB_Inspector.ps1`
Then open the generated text report in `usb_inspector_output` and share it for interpretation.


## Automated USB inspector run and confirmed topology (2026-11-28)
The user successfully ran `tools/usb_inspector/GD_USB_Inspector.ps1` and pasted the generated report. This supersedes the earlier note that the script had not yet been run and resolves the earlier uncertainty about the mouse's exact controller instance.

### Confirmed device mapping from the report
- Keyboard composite device: `USB\\VID_320F&PID_5000\\6&249C7F1&0&2`, bus-reported description "RGB Keyboard".
  - Keyboard HID interface: `HID\\VID_320F&PID_5000&MI_01&COL01`.
  - Additional keyboard-class HID interface: `HID\\VID_320F&PID_5000&MI_00`. Both belong to the same composite VID/PID device; do not infer an unrelated headset.
  - Parent root hub: `USB\\ROOT_HUB30\\5&310F9C93&0&0`.
  - Exact parent host-controller instance: `PCI\\VEN_1022&DEV_149C&SUBSYS_7B861462&REV_00\\4&8F327EB&0&0341`, Windows name "AMD USB 3.10 eXtensible Host Controller - 1.10 (Microsoft)".
  - Parent PCI Express Root Port hardware ID: `VEN_1022&DEV_1484`.
- Mouse composite device: `USB\\VID_04D9&PID_FC38\\6&2D7ADCD3&0&14`, bus-reported description "USB Gaming Mouse".
  - Mouse HID interface: `HID\\VID_04D9&PID_FC38&MI_00`.
  - Parent root hub: `USB\\ROOT_HUB30\\5&3335101&0&0`.
  - Exact parent host-controller instance: `PCI\\VEN_1022&DEV_43EE&SUBSYS_11421B21&REV_00\\4&2838272&0&000A`, Windows name "AMD USB 3.10 eXtensible Host Controller - 1.10 (Microsoft)".
  - Parent PCI Express Root Port hardware ID: `VEN_1022&DEV_1483`.
- Thus the keyboard and mouse are confirmed under different root-hub instances and different AMD host-controller instances. This is a topology observation only; it does not prove separate physical silicon, independent internal resources, reduced contention, or any latency advantage.
- Both are shown below USB 3.0 root hubs, but this report does **not** report negotiated device bus speed. Do not infer that either device is operating at USB 3.x speed; USB 2.0 devices commonly enumerate through USB 3.x root hubs.
- The report contains multiple HID interfaces per composite device. These are functions/interfaces of the same physical composite device, not separate physical peripherals.
- Output files were generated locally under `usb_inspector_output`; the raw report/CSV were pasted or saved by the user and are not committed as raw personal machine inventory.

### What remains unknown
- Negotiated USB speed for either device.
- Interrupt endpoint address, transfer type, maximum packet size, and descriptor `bInterval`.
- Actual USB transaction/report timing and jitter under controlled load.
- Physical switch transition, firmware scan/debounce timing, and end-to-end Geometry Dash input handling latency.

### Next step
Inspect the keyboard's descriptors with USBTreeView or implement a descriptor-reading utility that can query the relevant USB configuration/interface/endpoint descriptors. Record `bInterval` as a descriptor setting only; it is not a measurement of actual packet arrival timing or latency.


## USB Inspector v2 implementation (2026-11-29)
A second, native Windows C++ utility has been added at `tools/usb_inspector_v2/`.

- `usb_inspector_v2.cpp` enumerates accessible USB hub interfaces with SetupAPI, queries each hub's directly connected ports, and attempts to retrieve `USB_NODE_CONNECTION_INFORMATION_EX` connection details.
- It reports the negotiated connection speed exposed by the Windows hub driver, device VID/PID, USB device version, interface descriptors, endpoint addresses/directions, transfer types, maximum packet sizes, and endpoint `bInterval` values when the relevant IOCTLs succeed.
- It highlights the known keyboard `VID_320F&PID_5000` and mouse `VID_04D9&PID_FC38`.
- `build_and_run.bat` compiles with MSVC and runs the program; `README.md` documents usage and interpretation.
- Read-only: no driver, registry, device setting, topology, or input-path modifications.
- Important limitations: this initial implementation enumerates directly attached ports on accessible hub interfaces and does not recursively walk downstream hubs. USB drivers/controllers may deny or incompletely return descriptor IOCTLs. `bInterval` is a descriptor field, not measured packet cadence, USB jitter, physical switch timing, or game latency.
- **Validation status:** source has been committed but has not yet been compiled or tested on the user's Windows machine. Treat it as an initial implementation; inspect any MSVC errors and revise before interpreting output.

### Immediate user step
Download the repository's `tools/usb_inspector_v2/` folder (or download the three files individually), then run `build_and_run.bat` from the **x64 Native Tools Command Prompt for Visual Studio**. Send the generated timestamped report or any compiler errors. Do not run as Administrator unless ordinary access fails and a specific permission error is observed.


## USB Inspector v2 compiler-fix update (2026-11-29)
The user reported MSVC errors from the initial USB Inspector v2 source. The repository source at `tools/usb_inspector_v2/usb_inspector_v2.cpp` has been revised in commit `7652b91c6be0e002410c845edb85f4b40e26f0b5`.

Changes made:
- Added the Windows `winioctl.h` header for `CTL_CODE` and the `FILE_DEVICE_*`, `METHOD_*`, and `FILE_ANY_ACCESS` definitions used by USB IOCTL macros.
- Changed negotiated-speed formatting to handle the SDK's `UCHAR` speed field directly, avoiding an invalid implicit conversion to `USB_DEVICE_SPEED`.
- Reworked connection-information storage to allocate a buffer for the variable-length pipe list rather than instantiate the flexible-array structure as a local stack object.
- Parsed standard interface and endpoint descriptor fields from their specified byte offsets, avoiding dependence on optional SDK structure declarations.
- Used `offsetof(USB_DESCRIPTOR_REQUEST, Data)` for the descriptor payload offset.

**Validation status:** The corrected source has been committed to GitHub but has not yet been compiled on the user's Windows machine. Do not claim the errors are fully resolved until the user rebuilds it. The program remains read-only. Descriptor IOCTL access and downstream-hub traversal remain limitations; `bInterval` is not measured packet timing.


## USB Inspector v2 linker correction (2026-11-29)
- User's next build reached the linker but failed with unresolved external `GUID_DEVINTERFACE_USB_HUB`.
- Added `usbiodef.lib` to the source's MSVC pragma-link directives and to `build_and_run.bat`.
- Commits: source `3779ec29acdaa7f326e9e60851f4c90f355f614c`; build script `434a7283ef0d2661db176af649d11c03a2d44412`.
- Still awaiting a successful build and runtime report on the user's PC.


## USB Inspector v2 GUID definition correction (2026-11-29)
- User still encountered unresolved external `GUID_DEVINTERFACE_USB_HUB` after the prior library-link adjustment.
- Revised `tools/usb_inspector_v2/usb_inspector_v2.cpp` to include `initguid.h` immediately before `usbiodef.h`, defining the USB hub interface GUID in this translation unit instead of relying on an external GUID import symbol.
- Removed `usbiodef.lib` from the source pragma and batch link command; `setupapi.lib` remains.
- This workaround is committed but not yet compiled on the user's Windows machine. Replace both local files with the latest GitHub versions before rebuilding.


## USB Inspector v2 speed-enum correction (2026-11-29)
- The user's first successful runtime report showed both devices as Low Speed (1.5 Mbps), but the keyboard configuration included 64-byte interrupt endpoints. That combination is invalid for a standard low-speed interrupt endpoint (low-speed interrupt max packet size is 8 bytes).
- Inspection of the committed source found an off-by-one bug: it labeled Windows USB connection speed values as 1=Low, 2=Full, 3=High, 4=SuperSpeed. The Windows SDK `USB_DEVICE_SPEED` values are zero-based: 0=Low, 1=Full, 2=High, 3=SuperSpeed, 4=SuperSpeedPlus.
- Corrected `speedName()` and added the raw numeric speed value to each port's report in commit `b826af3cc0c37a1cdd6bd893e097c46e64799609`.
- The user's prior raw speed value was not printed, so do not claim final negotiated speeds from that first report. Given the source mapping, its displayed Low Speed corresponds to raw value 1 and therefore likely means Full Speed (12 Mbps), but confirm with a fresh run.
- The mouse endpoints have maxPacket=8 and the keyboard endpoints maxPacket=64; these are consistent with Full-Speed interrupt endpoints. The new report should show the raw speed to make interpretation auditable.
- For Full-Speed interrupt endpoints, bInterval is expressed in 1 ms frames; values 1, 2, and 4 indicate nominal descriptor service intervals of 1, 2, and 4 ms. This is not measured actual packet cadence, jitter, or switch-to-host latency.
- Build/runtime validation of this correction is pending. User must replace the source and rebuild before relying on the corrected labels.

## USB Inspector v2 successful runtime validation (2026-11-29)
The user replaced the stale local source, confirmed the new `raw=` output was present, performed a clean MSVC rebuild, and supplied a fresh report generated 2026-11-29 16:17:18. This is the first confirmed successful build **and** runtime validation of USB Inspector v2 with the corrected speed mapping.

### Confirmed results
- Mouse `VID_04D9:PID_FC38`: Windows connection speed raw value `1`, correctly displayed as **Full Speed (12 Mbps)**. Configuration has 3 interfaces and 84 descriptor bytes. Three interrupt IN endpoints:
  - `0x81`, max packet 8 bytes, `bInterval=1`.
  - `0x82`, max packet 8 bytes, `bInterval=2`.
  - `0x83`, max packet 8 bytes, `bInterval=4`.
- Keyboard `VID_320F:PID_5000`: Windows connection speed raw value `1`, correctly displayed as **Full Speed (12 Mbps)**. Configuration has 2 interfaces and 59 descriptor bytes. Two interrupt IN endpoints:
  - `0x81`, max packet 64 bytes, `bInterval=1`.
  - `0x82`, max packet 64 bytes, `bInterval=1`.
- The keyboard's 64-byte interrupt endpoints are consistent with Full-Speed operation and resolve the apparent Low-Speed/64-byte contradiction in the earlier report.
- The mouse and keyboard remain visible under separate root-hub instances in this report. This is topology information only; it does not prove reduced contention or a latency advantage.
- Both devices report `bcdUSB=0x0200` (USB 2.0 version field). This is not the same thing as negotiated bus speed; the connection speed field is what reports Full Speed here.

### Interpretation and limitations
- At Full Speed, interrupt endpoint `bInterval` is expressed in 1 ms frames. The mouse descriptor values 1, 2, and 4 therefore specify nominal service intervals of 1, 2, and 4 ms; the keyboard endpoints specify 1 ms.
- These are descriptor-requested service intervals, **not measured USB packet cadence**, proof that the mouse is actually delivering 1000 reports/s, measured jitter, physical switch latency, or end-to-end Geometry Dash latency.
- The corrected enum mapping is now runtime-validated: both devices returned raw value 1 and were labeled Full Speed (12 Mbps).
- USB Inspector v2 successfully examined two hub interfaces and found both known device matches. It remains a read-only descriptor/topology inspector, not a packet analyzer or latency measurement tool.

### Next research step
Keep the descriptor findings as the static USB baseline. Next, design a controlled, measurement-only way to observe actual HID report arrival timing (if feasible with available Windows interfaces or a USB protocol analyzer), and compare repeated host-observed timings under documented conditions. Do not infer actual polling jitter from `bInterval` alone or change ports/settings yet.



## HID mouse report timing monitor added (2026-11-29)
A read-only Windows HID report monitor has been added at tools/hid_mouse_report_monitor/.

- Source: hid_mouse_report_monitor.cpp; build/run helper: build_and_run.bat; instructions: README.md.
- Targets the confirmed Redragon mouse VID:PID 04D9:FC38 and enumerates Windows HID collections with Generic Desktop / Mouse usage (Usage Page 0x01, Usage 0x02).
- Opens the first matching mouse collection for shared read with overlapped ReadFile and QueryPerformanceCounter timestamps. Captures for 20 seconds and writes hid_mouse_reports.csv with report bytes, QPC ticks, elapsed microseconds, and intervals between completed reads.
- Sends no output reports, feature reports, configuration changes, or synthetic input. If shared read fails, it exits rather than attempting exclusive access.
- This measures when this user-mode process observes completed HID reads. It includes Windows/HID stack delivery and thread scheduling; it is not a USB bus timestamp, physical switch timestamp, or Geometry Dash event timestamp.
- USB Inspector v2's mouse descriptor has interface 0 marked HID Boot Mouse (class 0x03, subclass 0x01, protocol 0x02) with interrupt IN endpoint 0x81 and bInterval=1. Interface 1 is the boot keyboard interface (protocol 0x01), and interface 2 is another HID interface. The HID usage-based enumeration targets the mouse collection without hardcoding an endpoint address.
- The tool has been committed but has not yet been built or run on the user's PC. No timing results or performance improvement are claimed.
- Next: user downloads the new folder, builds in an x64 Native Tools Command Prompt, runs one 20-second capture while moving/clicking normally, and shares the console summary plus CSV. Review report format and whether multiple mouse collections are found before treating the data as a baseline.


## Keyboard HID report timing monitor added (2026-11-29)
The user clarified that Geometry Dash gameplay input is from the keyboard, not the mouse. The mouse-specific HID monitor is therefore not the relevant experiment for the user's primary gameplay input; retain it in the repository but do not ask the user to run it for GD keyboard measurements.

A keyboard-specific read-only monitor has been added at tools/hid_keyboard_report_monitor/.
- Source: hid_keyboard_report_monitor.cpp; build helper: build_and_run.bat; instructions: README.md.
- Targets the user's keyboard VID:PID 320F:5000 and enumerates HID collections with Generic Desktop / Keyboard usage (Usage Page 0x01, Usage 0x06).
- If multiple keyboard collections are found, it prints their device paths and asks the user to choose one. The known Windows keyboard interface was MI_01/COL01; choose the matching main keyboard collection if shown, rather than guessing.
- Opens the selected collection for shared read with overlapped ReadFile and QueryPerformanceCounter timestamps. Captures for 20 seconds and writes hid_keyboard_reports.csv with report bytes, QPC ticks, elapsed microseconds, and intervals between completed reads.
- The first capture should tap Up Arrow, F, N, and W individually with short pauses. Raw reports are recorded without assuming a report layout; decode key fields only after examining the actual data and descriptor.
- Sends no output reports, feature reports, configuration changes, or synthetic input. If shared read fails, it exits rather than attempting exclusive access.
- This measures when this user-mode process observes completed HID reads. It includes Windows/HID stack delivery and thread scheduling; it is not a USB bus timestamp, physical switch timestamp, keyboard scan timestamp, or Geometry Dash event timestamp.
- The tool has been committed but has not yet been built or run on the user's PC. No keyboard report timing results or performance improvement are claimed.
- Next: user downloads the new folder, builds in an x64 Native Tools Command Prompt, runs a 20-second capture with the four keys tested separately, and shares the console output plus CSV. If multiple keyboard collections are listed, confirm the selected device path before interpreting the capture.
