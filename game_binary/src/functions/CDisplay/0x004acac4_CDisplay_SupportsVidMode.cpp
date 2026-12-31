extern int g_0x00602608; // best guess: Login_CharSelect_or_InGame_

// 0x004acac4 CDisplay::SupportsVidMode

#include "CDisplay.h"
int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10
#include "EQGfx_Dx8.h"   // t3dDeviceSupportsResolution



// 0x004acac4
int CDisplay::SupportsVidMode(int videoModeId)
{
    int result = 0;
    fdebug((const char*)("In CDisplay::SupportsVideoMode();"));   // 0x00564b10; 0x00604e18
    int flags;
    switch (videoModeId) {
    case 1:
        flags = ((g_0x00602608 != 0x10) - 1 & 0xfffe0002) + 0x20000;
        break;
    case 2:
        flags = ((g_0x00602608 != 0x10) - 1 & 0xfffc0004) + 0x40000;
        break;
    case 3:
        flags = ((g_0x00602608 != 0x10) - 1 & 0xfff80008) + 0x80000;
        break;
    case 4:
        flags = ((g_0x00602608 != 0x10) - 1 & (int)0xfff00010) + 0x100000;
        break;
    default:
        goto done;
    }
    if (t3dDeviceSupportsResolution(flags)) {   // 0x007f9974
        result = 1;
    }
done:
    fdebug((const char*)("Out CDisplay::SupportsVideoMode();"));   // 0x00564b10; 0x00604df4
    return result;
}
