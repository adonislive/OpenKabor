
// 0x004a9197 CDisplay_StartWorldDisplay_Bailout

#include <stdlib.h>  // exit (the real C runtime header)
#include "CDisplay.h"
#include "EQGfx_Dx8.h"   // t3dReleaseDevice
int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10
void __cdecl KillMouse();   // 0x0055b79a
extern "C" __declspec(noreturn) void __cdecl exit(int);  // 0x005c8e8b

extern "C" __declspec(dllimport) int __stdcall DestroyWindow(int);  // 0x005e3280 DestroyWindow IAT
extern "C" __declspec(dllimport) int __stdcall MessageBoxA(int, const char*, int, int);  // 0x005e3284 MessageBox IAT


// 0x004a9197
void CDisplay::StartWorldDisplay_Bailout(const char* errorMessage) {
    fdebug((const char*)((int)"StartWorldDisplay() is bailing out: %s.\n"), errorMessage);   // 0x00564b10; 0x00604cdc
    t3dReleaseDevice();   // 0x007f9aa4
    KillMouse();   // 0x0055b79a
    DestroyWindow(Hwnd); // 0x005e3280
    MessageBoxA(0, errorMessage, (int)"Unable to load World", 0); // 0x005e3284; 0x00604cc4
    exit(-43);  // 0x005c8e8b
}
