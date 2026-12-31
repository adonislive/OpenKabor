#include "rdplib.h"   // rdplib declarations (real names, one header)

// 0x00562fe0 time_get_ms -- rdplib utime.c (eqmac.exe _time_get_ms, next to _sleep_ms as here; callgraph label
// time_get_ms_GetTime, kind import). Not a linker stub: 16-aligned and 0x90-padded like its rdplib neighbours.
// Added for the link (game .text where no function file started).
#pragma optimize("t", on)
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime(void);  // 0x005e32c8 WINMM!timeGetTime
// 0x00562fe0
unsigned int __cdecl time_get_ms() {
    return timeGetTime(); // 0x005e32c8
}
#pragma optimize("", on)
