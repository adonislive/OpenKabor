// 0x0046b0ed EQ_Main12::EQ_Main12 [SEH frame]

typedef int (__stdcall *SetRectFn)(void*, int, int, int, int);
extern "C" __declspec(dllimport) int __stdcall SetRect(void*, int, int, int, int); // 0x005e32b0 SetRect
extern "C" char* __cdecl strcpy(char*, const char*);
extern "C" unsigned char g_0x008092d8;

#include "EQ_Main12.h"
#include "EQMisc.h"   // g_bNewUI
extern "C" char strings_SpelgemsBmp[];   // 0x00600efc (the block; uses below at offsets into it)

EQ_Main12::EQ_Main12()   // the compiler calls EQ_Overlay() and stores the vtable (0x005e78a8)
{
    SetRectFn setRect = SetRect; // 0x005e32b0
    Active = 0;
    Buttons = 0;
    NeedsFullRedraw = 0;
    setRect(DestRect, 0, 0, 0x400, 0x300);
    setRect(SourceRect, 0, 0, 0x280, 0x1e0);
    strcpy(ResourceFile, "Overlays.t3d");   // 0x005fea70
    strcpy(BitmapFile, strings_SpelgemsBmp + 16);   // 0x00600f0c
    if (!g_bNewUI) {
        LoadOverlayIfUsingOldUI(0, 0);
    }
    IgnoreBounds = 0;
}
