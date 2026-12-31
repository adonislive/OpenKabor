#include "CDisplay.h"
#include "EQ_CreateBS.h"
typedef int (__stdcall *SetRectFn)(void*, int, int, int, int);
extern "C" __declspec(dllimport) int __stdcall SetRect(void*, int, int, int, int); // 0x005e32b0 SetRect
extern "C" char* __cdecl strcpy(char*, const char*);


#include "EQ_Overlay.h"

#pragma optimize("a", on)

// 0x0044b587 EQ_CreateBS_EQ_CreateBS
EQ_CreateBS::EQ_CreateBS()   // on EQ_CreateBS.h's class (was the local EQ_CreateBS_b587: EQ_Overlay with a declared-only virtual dtor)
{
    SetRectFn sr = SetRect; // 0x005e32b0
    Active = 0;
    Buttons = 0;
    sr(DestRect, 0, 0, 0x180, 0x1e0);
    sr(SourceRect, 0, 0, 0x180, 0x1e0);
    strcpy(ResourceFile, "Overlays.t3d");   // 0x005fea70
    if (g_pDisplay->BmpWad[5])
        strcpy(BitmapFile, "ccreate2dialogl.bmp");   // 0x005fec0c
    else if (g_pDisplay->BmpWad[2])
        strcpy(BitmapFile, "ccreate2dialoga.bmp");   // 0x005febf8
    else
        strcpy(BitmapFile, "ccreate2.bmp");   // 0x005febe8
    load(1, 0);
    EQ_CreateBS::DefineImages();   // qualified: a direct call, as eqgame's (the method is virtual now) // 0x0044b668
}

#pragma optimize("", on)
