#include "CDisplay.h"
typedef int (__stdcall *SetRectFn)(void*, int, int, int, int);
extern "C" __declspec(dllimport) int __stdcall SetRect(void*, int, int, int, int); // 0x005e32b0 SetRect
extern "C" char* __cdecl strcpy(char*, const char*);


#include "EQ_CreateBS4.h"

#pragma optimize("a", on)

// 0x0044b8b1 EQ_CreateBS4_EQ_CreateBS4 (on the header class)
EQ_CreateBS4::EQ_CreateBS4() {   // the compiler calls EQ_Overlay() and stores the vtable (0x005e772c)
    SetRectFn sr = SetRect; // 0x005e32b0
    Active = 0;
    Buttons = 0;
    sr(DestRect, 0, 0, 0x280, 0x1e0);
    sr(SourceRect, 0, 0, 0x280, 0x1e0);
    strcpy(ResourceFile, "Overlays.t3d");   // 0x005fea70
    if (g_pDisplay->BmpWad[2])
        strcpy(BitmapFile, "locnewy.bmp");   // 0x005fec54
    else
        strcpy(BitmapFile, "locgold.bmp");   // 0x005fec48
    load(0, 0);
}

// (the copy of EQ_CreateBS5's ctor 0x0044b97b that sat here -- a duplicate definition with its own file -- was removed)

#pragma optimize("", on)
