# GD Input Research - USB Inspector
# Read-only Windows PnP inventory and parent-chain report.
$ErrorActionPreference = 'SilentlyContinue'
function Get-Prop([string]$Id, [string]$Key) {
  $p = Get-PnpDeviceProperty -InstanceId $Id -KeyName $Key -ErrorAction SilentlyContinue
  if ($p) { return ($p.Data -join '; ') }; return ''
}
function Get-Chain([string]$Id) {
  $seen = @{}
  for ($i=0; $i -lt 12 -and $Id; $i++) {
    if ($seen.ContainsKey($Id)) { break }; $seen[$Id] = $true
    $d = Get-PnpDevice -InstanceId $Id -ErrorAction SilentlyContinue
    if ($d) { $name=$d.FriendlyName; if (-not $name) {$name=$d.Class}; Write-Output "  $name [$Id]" } else { Write-Output "  [$Id]"; break }
    $Id = Get-Prop $Id 'DEVPKEY_Device_Parent'
  }
}
$all = @(Get-PnpDevice -PresentOnly)
$usb = @($all | Where-Object { $_.InstanceId -match '^(USB|HID)\\' })
$targets = @($usb | Where-Object { $_.InstanceId -match 'VID_320F&PID_5000|VID_04D9&PID_FC38' })
$folder = Join-Path $PSScriptRoot 'usb_inspector_output'; New-Item -ItemType Directory -Path $folder -Force | Out-Null
$stamp = Get-Date -Format 'yyyyMMdd_HHmmss'; $report = Join-Path $folder "usb_report_$stamp.txt"; $csv = Join-Path $folder "usb_devices_$stamp.csv"
"GD INPUT RESEARCH - USB INSPECTOR`r`nGenerated: $(Get-Date)`r`nComputer: $env:COMPUTERNAME" | Out-File $report -Encoding utf8
"`r`n=== KNOWN KEYBOARD / MOUSE ===" | Out-File $report -Append -Encoding utf8
if (-not $targets) { 'No known VID/PID matches; see full inventory.' | Out-File $report -Append -Encoding utf8 }
foreach ($d in $targets) {
  "`r`nDEVICE: $($d.FriendlyName)`r`nClass: $($d.Class)`r`nStatus: $($d.Status)`r`nInstance ID: $($d.InstanceId)`r`nParent chain (device to controller):" | Out-File $report -Append -Encoding utf8
  Get-Chain $d.InstanceId | Out-File $report -Append -Encoding utf8
  foreach ($key in @('DEVPKEY_Device_BusReportedDeviceDesc','DEVPKEY_Device_Manufacturer','DEVPKEY_Device_LocationInfo','DEVPKEY_Device_LocationPaths','DEVPKEY_Device_Parent','DEVPKEY_Device_Service','DEVPKEY_Device_EnumeratorName','DEVPKEY_Device_BusNumber','DEVPKEY_Device_Address','DEVPKEY_Device_ContainerId')) { $v=Get-Prop $d.InstanceId $key; if ($v) { "$key : $v" | Out-File $report -Append -Encoding utf8 } }
}
$rows = foreach ($d in ($usb | Sort-Object Class,FriendlyName,InstanceId)) { [pscustomobject]@{ Class=$d.Class; FriendlyName=$d.FriendlyName; Status=$d.Status; InstanceId=$d.InstanceId; Parent=(Get-Prop $d.InstanceId 'DEVPKEY_Device_Parent'); Location=(Get-Prop $d.InstanceId 'DEVPKEY_Device_LocationInfo'); LocationPaths=(Get-Prop $d.InstanceId 'DEVPKEY_Device_LocationPaths'); BusDescription=(Get-Prop $d.InstanceId 'DEVPKEY_Device_BusReportedDeviceDesc'); Manufacturer=(Get-Prop $d.InstanceId 'DEVPKEY_Device_Manufacturer') } }
$rows | Export-Csv $csv -NoTypeInformation -Encoding UTF8
"`r`n=== USB / HID INVENTORY ===" | Out-File $report -Append -Encoding utf8
$rows | Format-Table Class,FriendlyName,Status,InstanceId -Wrap -AutoSize | Out-String -Width 260 | Out-File $report -Append -Encoding utf8
"`r`n=== USB HOST CONTROLLERS ===" | Out-File $report -Append -Encoding utf8
$all | Where-Object { $_.FriendlyName -match 'USB.*Host Controller|USB.*eXtensible Host Controller' } | Format-Table FriendlyName,Status,InstanceId -Wrap -AutoSize | Out-String -Width 260 | Out-File $report -Append -Encoding utf8
@("`r`n=== LIMITATIONS ===",'Read-only Windows Plug-and-Play inventory and parent-chain report.','Composite USB devices can expose several HID interfaces; multiple rows may belong to one physical device.','Windows PnP properties do not consistently expose endpoint descriptors or bInterval.','This report does not measure actual USB packet timing, polling jitter, electrical switch timing, or Geometry Dash latency.','For endpoint transfer type and bInterval, use a USB descriptor query/viewer; descriptor bInterval is not a measurement of actual packet timing.') | Out-File $report -Append -Encoding utf8
Write-Host "`nInspection complete." -ForegroundColor Green; Write-Host "Report: $report"; Write-Host "CSV: $csv"; Read-Host 'Press Enter to close'