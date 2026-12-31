#include "CDisplay.h"
typedef int (__stdcall *SetRectFn)(void*, int, int, int, int);
extern "C" __declspec(dllimport) int __stdcall SetRect(void*, int, int, int, int); // 0x005e32b0 SetRect
extern "C" char* __cdecl strcpy(char*, const char*);


#include "EQ_CreateBS5.h"

#pragma optimize("a", on)

// (the copy of EQ_CreateBS4's ctor 0x0044b8b1 that sat here -- a duplicate definition with its own file -- was removed)

// 0x0044b97b EQ_CreateBS5_EQ_CreateBS5 (on the header class)
EQ_CreateBS5::EQ_CreateBS5() {   // the compiler calls EQ_Overlay() and stores the vtable (0x005e773c)
    SetRectFn sr = SetRect; // 0x005e32b0
    Active = 0;
    Buttons = 0;
    sr(DestRect, 0, 0, 0x280, 0x1e0);
    sr(SourceRect, 0, 0, 0x280, 0x1e0);
    strcpy(ResourceFile, "Overlays.t3d");   // 0x005fea70
    if (g_pDisplay->BmpWad[2])
        strcpy(BitmapFile, "locnewr.bmp");   // 0x005fec6c
    else
        strcpy(BitmapFile, "locred.bmp");   // 0x005fec60
    load(0, 0);
}

#pragma optimize("", on)
