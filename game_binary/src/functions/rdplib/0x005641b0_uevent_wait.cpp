
// 0x005641b0 uevent_wait
#include "rdplib.h"   // rdplib declarations (real names, one header)
typedef void* HANDLE;
typedef unsigned long DWORD;
typedef int BOOL;
extern "C" __declspec(dllimport) DWORD __stdcall WaitForSingleObjectEx(HANDLE, DWORD, BOOL);
#pragma optimize("t", on)
// 0x005641b0
void __cdecl uevent_wait(uevent_t* event) {
    HANDLE h = event->event;
    WaitForSingleObjectEx(h, (DWORD)-1, 0);
}
#pragma optimize("", on)
