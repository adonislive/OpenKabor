// 0x0046be48 EQ_Main2::EQ_Main2 [SEH frame]

typedef int (__stdcall *SetRectFn)(void*, int, int, int, int);
extern "C" __declspec(dllimport) int __stdcall SetRect(void*, int, int, int, int); // 0x005e32b0 SetRect
extern "C" char* __cdecl strcpy(char*, const char*);
extern "C" unsigned char g_0x008092d8;

#include "EQ_Main2.h"
#include "EQMisc.h"   // g_bNewUI
extern char strings_Bmaster1Bmp[];   // 0x00600f9c (the block; uses below at offsets into it)

EQ_Main2::EQ_Main2()   // the compiler calls EQ_Overlay() and stores the vtable (0x005e7928)
{
    SetRectFn setRect = SetRect; // 0x005e32b0
    Active = 0;
    Buttons = 0;
    NeedsFullRedraw = 0;
    setRect(DestRect, 0, 0, 0x400, 0x300);
    setRect(SourceRect, 0, 0, 0x280, 0x1e0);
    strcpy(ResourceFile, "Overlays.t3d");   // 0x005fea70
    strcpy(BitmapFile, strings_Bmaster1Bmp + 28);   // 0x00600fb8
    if (!g_bNewUI) {
        LoadOverlayIfUsingOldUI(0, 0);
    }
    IgnoreBounds = 0;
}
