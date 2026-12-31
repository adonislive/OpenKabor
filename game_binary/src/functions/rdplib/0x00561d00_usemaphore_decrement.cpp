
// 0x00561d00 usemaphore_decrement
#include "rdplib.h"   // rdplib declarations (real names, one header)
extern "C" __declspec(dllimport) int __stdcall WaitForSingleObjectEx(int, int, int);
#pragma optimize("ta", on)
// 0x00561d00
unsigned int __cdecl usemaphore_decrement(usemaphore_t* sem, unsigned int timeout) {
    int x = 0; int handle = (int)sem->semid;
    if (WaitForSingleObjectEx(handle, timeout, x) == 0) x = 1; return x; }   // 0x005e31e8
#pragma optimize("", on)
