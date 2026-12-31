void Init_EQGfx_Dx8_turnoff();   // definer's C++ declaration; 0x005493e8
extern "C" __declspec(dllimport) int __stdcall FreeLibrary(void*); // 0x005e311c FreeLibrary
#include "EQGfx_Dx8.h"   // g_hGfxDLL
extern int g_0x007f9c50; // best guess: EQ_POINTER_GRAPHICS_DLL

// 0x0054be1e Init_EQGfx_Dx8_freememory
int __cdecl Init_EQGfx_Dx8_freememory() {   // 0x0054be1e
    Init_EQGfx_Dx8_turnoff();   // 0x005493e8
    int h = g_hGfxDLL;   // 0x007f9c50
    if (h) {
        FreeLibrary((void*)h); // 0x005e311c
        g_hGfxDLL = 0;   // 0x007f9c50
    }
    return 0;
}
