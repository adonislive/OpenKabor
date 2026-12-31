// 0x0046ac6f EQ_Main16_EQ_Main16
#include <string.h>  // strcpy (the real C runtime header)
typedef int (__stdcall *SetRectFn)(void*, int, int, int, int);
extern "C" __declspec(dllimport) int __stdcall SetRect(void*, int, int, int, int); // 0x005e32b0 SetRect

#include "EQ_Main16.h"

EQ_Main16::EQ_Main16()   // the compiler calls EQ_Overlay() and stores the vtable (0x005e7848)
{
    SetRectFn setRect = SetRect; // 0x005e32b0
    Active = 0;
    Buttons = 0;
    NeedsFullRedraw = 0;
    setRect(DestRect, 0, 0, 0x400, 0x300);
    setRect(SourceRect, 0, 0, 0x280, 0x1e0);
    strcpy(ResourceFile, "Overlays.t3d");  // 0x005c63c0
    strcpy(BitmapFile, "bbblank1.bmp");  // 0x005c63c0
    loadOverlay(0, 0);
    IgnoreBounds = 0;
}
