typedef int (__stdcall *SetRectFn)(void*, int, int, int, int);
extern "C" __declspec(dllimport) int __stdcall SetRect(void*, int, int, int, int); // 0x005e32b0 SetRect
extern "C" char* __cdecl strcpy(char*, const char*);

#include "EQ_CreateBS2.h"

#pragma optimize("a", on)

// 0x0044b732 EQ_CreateBS2_EQ_CreateBS2 (on the header class)
EQ_CreateBS2::EQ_CreateBS2()   // the compiler calls EQ_Overlay() and stores the vtable (0x005e770c)
{
    SetRectFn sr = SetRect; // 0x005e32b0
    Active = 0;
    Buttons = 0;
    sr(DestRect, 0, 0, 0x280, 0x1e0);
    sr(SourceRect, 0, 0, 0x280, 0x1e0);
    strcpy(ResourceFile, "Overlays.t3d");   // 0x005fea70
    strcpy(BitmapFile, "godscreen.bmp");   // 0x005fec20
    load(0, 0);
}

#pragma optimize("", on)
