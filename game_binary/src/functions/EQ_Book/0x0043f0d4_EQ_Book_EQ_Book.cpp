typedef int (__stdcall *SetRectFn)(void*, int, int, int, int);
extern "C" __declspec(dllimport) int __stdcall SetRect(void*, int, int, int, int); // 0x005e32b0 SetRect
extern "C" char* __cdecl strcpy(char*, const char*);
extern "C" unsigned char g_0x008092d8;

#include "EQ_Overlay.h"

#pragma optimize("a", on)

#include "EQ_Book.h"
#include "EQMisc.h"   // g_bNewUI

// 0x0043f0d4 EQ_Book_EQ_Book
EQ_Book::EQ_Book(int)
{
    SetRectFn sr = SetRect; // 0x005e32b0
    PressedButton = -1;
    Active = 0;
    MouseDown = 0;
    Unknown088 = 0;
    Unknown08C = 0;
    Unknown094 = 0;
    Unknown098 = 0;
    Item = 0;
    Buttons = 0;
    sr(DestRect, 0, 0, 0x280, 0x1e0);
    sr(SourceRect, 0, 0, 0x280, 0x1e0);
    strcpy(ResourceFile, "Overlays.t3d");   // 0x005fea70
    strcpy(BitmapFile, "Bag.bmp");   // 0x005feaa8
    if (!g_bNewUI)
        load(1, 0);
}

#pragma optimize("", on)
