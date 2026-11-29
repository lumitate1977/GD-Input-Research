// GD Input Research - USB Inspector v2 (read-only)
// Queries accessible USB hubs, connected-port speed, and configuration endpoint descriptors.
// bInterval is a descriptor setting, NOT measured packet timing or latency.
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <setupapi.h>
#include <usbiodef.h>
#include <usb.h>
#include <usbioctl.h>
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <iomanip>
#include <algorithm>
#pragma comment(lib, "setupapi.lib")

std::wstring speedName(USB_DEVICE_SPEED s) {
 switch(s) { case UsbLowSpeed:return L"Low (1.5 Mbps)"; case UsbFullSpeed:return L"Full (12 Mbps)"; case UsbHighSpeed:return L"High (480 Mbps)"; case UsbSuperSpeed:return L"SuperSpeed (5 Gbps)"; default:return L"Unknown"; }
}
std::wstring hx(unsigned v, int width=2) { std::wstringstream x; x<<L"0x"<<std::uppercase<<std::hex<<std::setw(width)<<std::setfill(L'0')<<v; return x.str(); }
std::wstring transfer(BYTE a) { switch(a&3) {case 0:return L"Control";case 1:return L"Isochronous";case 2:return L"Bulk";default:return L"Interrupt";} }

bool getPorts(HANDLE h, ULONG& n) {
 USB_NODE_INFORMATION ni{}; ni.NodeType=UsbHub; DWORD got=0;
 if(!DeviceIoControl(h,IOCTL_USB_GET_NODE_INFORMATION,&ni,sizeof ni,&ni,sizeof ni,&got,nullptr)) return false;
 n=ni.u.HubInformation.HubDescriptor.bNumberOfPorts; return true;
}
bool getConn(HANDLE h, ULONG p, USB_NODE_CONNECTION_INFORMATION_EX& ci) {
 ZeroMemory(&ci,sizeof ci); ci.ConnectionIndex=p; DWORD got=0;
 return DeviceIoControl(h,IOCTL_USB_GET_NODE_CONNECTION_INFORMATION_EX,&ci,sizeof ci,&ci,sizeof ci,&got,nullptr)!=FALSE;
}
bool descriptor(HANDLE h, ULONG port, UCHAR type, UCHAR index, USHORT len, std::vector<BYTE>& out) {
 std::vector<BYTE> b(sizeof(USB_DESCRIPTOR_REQUEST)+len,0);
 auto*r=reinterpret_cast<USB_DESCRIPTOR_REQUEST*>(b.data()); r->ConnectionIndex=port;
 r->SetupPacket.bmRequest=0x80; r->SetupPacket.bRequest=USB_REQUEST_GET_DESCRIPTOR;
 r->SetupPacket.wValue=static_cast<USHORT>((type<<8)|index); r->SetupPacket.wIndex=0; r->SetupPacket.wLength=len;
 DWORD got=0; if(!DeviceIoControl(h,IOCTL_USB_GET_DESCRIPTOR_FROM_NODE_CONNECTION,b.data(),(DWORD)b.size(),b.data(),(DWORD)b.size(),&got,nullptr)) return false;
 size_t off=sizeof(USB_DESCRIPTOR_REQUEST); if(got<=off) return false;
 size_t n=std::min<size_t>(len,got-off); out.assign(b.begin()+off,b.begin()+off+n); return !out.empty();
}
void configReport(HANDLE h, ULONG port, std::wofstream& f) {
 std::vector<BYTE> first;
 if(!descriptor(h,port,USB_CONFIGURATION_DESCRIPTOR_TYPE,0,sizeof(USB_CONFIGURATION_DESCRIPTOR),first)||first.size()<sizeof(USB_CONFIGURATION_DESCRIPTOR)) { f<<L"  Configuration descriptor unavailable (IOCTL may be unsupported).\n"; return; }
 auto*c=reinterpret_cast<const USB_CONFIGURATION_DESCRIPTOR*>(first.data()); USHORT total=c->wTotalLength;
 std::vector<BYTE> raw; if(total<9||!descriptor(h,port,USB_CONFIGURATION_DESCRIPTOR_TYPE,0,total,raw)) { f<<L"  Full configuration descriptor unavailable.\n"; return; }
 f<<L"  Configuration value="<<(unsigned)c->bConfigurationValue<<L", interfaces="<<(unsigned)c->bNumInterfaces<<L", bytes="<<total<<L"\n";
 int iface=-1; unsigned endpoints=0;
 for(size_t i=0;i+2<=raw.size();) {
  BYTE len=raw[i],type=raw[i+1]; if(len<2||i+len>raw.size()) break;
  if(type==USB_INTERFACE_DESCRIPTOR_TYPE&&len>=sizeof(USB_INTERFACE_DESCRIPTOR)) {
   auto*d=reinterpret_cast<const USB_INTERFACE_DESCRIPTOR*>(&raw[i]); iface=d->bInterfaceNumber;
   f<<L"    Interface "<<iface<<L" alt="<<(unsigned)d->bAlternateSetting<<L" class="<<hx(d->bInterfaceClass)<<L" subclass="<<hx(d->bInterfaceSubClass)<<L" protocol="<<hx(d->bInterfaceProtocol)<<L"\n";
  } else if(type==USB_ENDPOINT_DESCRIPTOR_TYPE&&len>=sizeof(USB_ENDPOINT_DESCRIPTOR)) {
   auto*e=reinterpret_cast<const USB_ENDPOINT_DESCRIPTOR*>(&raw[i]); ++endpoints;
   f<<L"      Endpoint "<<hx(e->bEndpointAddress)<<L" interface="<<iface<<L" "<<((e->bEndpointAddress&0x80)?L"IN":L"OUT")
    <<L" type="<<transfer(e->bmAttributes)<<L" maxPacket="<<(e->wMaxPacketSize&0x7ff)<<L" bInterval="<<(unsigned)e->bInterval<<L"\n";
  }
  i+=len;
 }
 if(!endpoints) f<<L"    No endpoint descriptors parsed.\n";
}
std::wstring devicePath(HDEVINFO set, SP_DEVICE_INTERFACE_DATA& id) {
 DWORD need=0; SetupDiGetDeviceInterfaceDetailW(set,&id,nullptr,0,&need,nullptr); if(!need)return L"";
 std::vector<BYTE>b(need); auto*d=reinterpret_cast<SP_DEVICE_INTERFACE_DETAIL_DATA_W*>(b.data()); d->cbSize=sizeof(*d);
 if(!SetupDiGetDeviceInterfaceDetailW(set,&id,d,need,nullptr,nullptr))return L""; return d->DevicePath;
}
int wmain() {
 SYSTEMTIME t{}; GetLocalTime(&t); std::wstringstream fn;
 fn<<L"usb_inspector_v2_"<<t.wYear<<std::setw(2)<<std::setfill(L'0')<<t.wMonth<<std::setw(2)<<t.wDay<<L"_"<<std::setw(2)<<t.wHour<<std::setw(2)<<t.wMinute<<std::setw(2)<<t.wSecond<<L".txt";
 std::wofstream f(fn.str()); if(!f){std::wcerr<<L"Cannot create report in current folder.\n";return 1;}
 f<<L"GD INPUT RESEARCH - USB INSPECTOR v2\nGenerated "<<t.wYear<<L"-"<<t.wMonth<<L"-"<<t.wDay<<L" "<<t.wHour<<L":"<<t.wMinute<<L":"<<t.wSecond<<L"\n\n";
 HDEVINFO set=SetupDiGetClassDevsW(&GUID_DEVINTERFACE_USB_HUB,nullptr,nullptr,DIGCF_PRESENT|DIGCF_DEVICEINTERFACE);
 if(set==INVALID_HANDLE_VALUE){f<<L"Hub enumeration failed: "<<GetLastError()<<L"\n";return 1;}
 unsigned hubs=0,portsSeen=0,targets=0;
 for(DWORD ix=0;;++ix){
  SP_DEVICE_INTERFACE_DATA id{};id.cbSize=sizeof id;
  if(!SetupDiEnumDeviceInterfaces(set,nullptr,&GUID_DEVINTERFACE_USB_HUB,ix,&id)){if(GetLastError()==ERROR_NO_MORE_ITEMS)break;continue;}
  auto path=devicePath(set,id);if(path.empty())continue;
  HANDLE h=CreateFileW(path.c_str(),GENERIC_WRITE,FILE_SHARE_READ|FILE_SHARE_WRITE,nullptr,OPEN_EXISTING,0,nullptr);
  if(h==INVALID_HANDLE_VALUE)h=CreateFileW(path.c_str(),0,FILE_SHARE_READ|FILE_SHARE_WRITE,nullptr,OPEN_EXISTING,0,nullptr);
  if(h==INVALID_HANDLE_VALUE){f<<L"Hub "<<ix<<L" open failed, error="<<GetLastError()<<L"\n";continue;}
  ++hubs;ULONG count=0;f<<L"==================================================\nHUB "<<ix<<L"\n"<<path<<L"\n";
  if(!getPorts(h,count)){f<<L"Port query failed, error="<<GetLastError()<<L"\n";CloseHandle(h);continue;} f<<L"Ports: "<<count<<L"\n";
  for(ULONG p=1;p<=count;++p){USB_NODE_CONNECTION_INFORMATION_EX ci{};if(!getConn(h,p,ci)||ci.ConnectionStatus!=DeviceConnected)continue;
   ++portsSeen;auto&d=ci.DeviceDescriptor;bool kb=d.idVendor==0x320F&&d.idProduct==0x5000;bool ms=d.idVendor==0x04D9&&d.idProduct==0xFC38;if(kb||ms)++targets;
   f<<L"\nPORT "<<p<<L" CONNECTED"<<(kb?L" [RESEARCH KEYBOARD]":ms?L" [RESEARCH MOUSE]":L"")<<L"\n  Speed: "<<speedName(ci.Speed)
    <<L"\n  Address: "<<(unsigned)ci.DeviceAddress<<L"\n  VID:PID: "<<hx(d.idVendor,4)<<L":"<<hx(d.idProduct,4)
    <<L"\n  bcdUSB: "<<hx(d.bcdUSB,4)<<L"\n  Class/Subclass/Protocol: "<<hx(d.bDeviceClass)<<L"/"<<hx(d.bDeviceSubClass)<<L"/"<<hx(d.bDeviceProtocol)
    <<L"\n  Is hub: "<<(ci.DeviceIsHub?L"yes":L"no")<<L"\n";
   configReport(h,p,f);
  }
  CloseHandle(h);
 }
 SetupDiDestroyDeviceInfoList(set);
 f<<L"\nSUMMARY\nHub interfaces opened: "<<hubs<<L"\nConnected ports examined: "<<portsSeen<<L"\nKnown keyboard/mouse matches: "<<targets
  <<L"\n\nLIMITATIONS\n- bInterval is a descriptor value, not measured USB packet timing or jitter.\n- This does not measure switch electrical actuation, keyboard scan/debounce, OS scheduling, or game input latency.\n- Some USB drivers may block descriptor IOCTLs or return incomplete descriptors.\n- This version enumerates accessible hubs and their direct ports; it does not recursively traverse downstream hubs.\n";
 f.close();std::wcout<<L"USB Inspector v2 finished. Report: "<<fn.str()<<L"\nPaste the report here.\n";return 0;
}