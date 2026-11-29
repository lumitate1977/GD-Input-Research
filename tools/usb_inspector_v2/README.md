# USB Inspector v2

Read-only Windows utility that enumerates accessible USB hubs and connected ports, queries negotiated connection speed, and attempts to retrieve USB configuration/interface/endpoint descriptors.

## Build and run
1. Open **x64 Native Tools Command Prompt for Visual Studio**.
2. Change directory to this folder.
3. Run `build_and_run.bat`.
4. The program writes a timestamped `usb_inspector_v2_*.txt` report in the current folder.
5. Paste the report into the research chat.

The program marks the known keyboard (`VID_320F&PID_5000`) and mouse (`VID_04D9&PID_FC38`). It does not alter drivers, registry values, device settings, or USB topology.

## Interpretation
`bInterval` is the endpoint descriptor's declared interval, not measured packet cadence, jitter, or end-to-end input latency. The reported speed is the negotiated speed exposed by the Windows hub driver, not the hub/controller's advertised maximum. Some drivers may deny descriptor queries or return incomplete data. This first version queries directly attached ports and does not recursively traverse downstream hubs.
