
#include "rdplib.h"   // rdplib declarations (real names, one header)
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);
#pragma optimize("t", on)
// 0x00563a90
unsigned int __cdecl serial_get_stall_time(serial_t* cs){
 unsigned int actual=0; EnterCriticalSection(&cs->lock);
 int handle=(int)cs->tx_in_progress.list.head;
 if(handle!=0){ int buf=(int)((rdp_link_t*)handle)->item;   // the oldest write in progress (serial_tx_buf_t)
  if(buf!=0){ unsigned int threshold=(((serial_tx_buf_t*)buf)->write_size*9000/0xe100)*2;
   actual=time_get_ms() /* 0x00562fe0 */-((serial_tx_buf_t*)buf)->start_time;
   if(actual>threshold) actual-=threshold; else actual=0; } }
 LeaveCriticalSection(&cs->lock); return actual; }
#pragma optimize("", on)
