#include "rdplib.h"   // rdplib declarations (real names, one header)
#include "EQMisc.h"

// 0x00562ff0 sleep_ms
#pragma optimize("t", on)
extern "C" __declspec(dllimport) int __stdcall Sleep(unsigned int);  // 0x005e315c Sleep
// 0x00562ff0
void __cdecl sleep_ms(unsigned int ms) {
    Sleep(ms); // 0x005e315c
}
#pragma optimize("", on)
