// 0x0044d4b4 EQ_DragItem3_EQ_DragItem3
#include <string.h>  // strcpy (the real C runtime header)
typedef int (__stdcall *SetRectFn)(void*, int, int, int, int);
extern "C" __declspec(dllimport) int __stdcall SetRect(void*, int, int, int, int); // 0x005e32b0 SetRect
extern "C" unsigned char g_0x008092d8;

#include "EQ_DragItem3.h"
#include "EQMisc.h"   // g_bNewUI
extern "C" char strings_DragItem02Bmp[];   // 0x005fec94 (the block; uses below at offsets into it)

EQ_DragItem3::EQ_DragItem3()   // the compiler calls EQ_Overlay() and stores the vtable (0x005e7780)
{
    SetRectFn setRect = SetRect; // 0x005e32b0
    Active = 0;
    Buttons = 0;
    setRect(DestRect, 0, 0, 0x280, 0x1e0);
    setRect(SourceRect, 0, 0, 0x280, 0x1e0);
    strcpy(ResourceFile, "Overlays.t3d");  // 0x005c63c0; 0x005fea70
    strcpy(BitmapFile, strings_DragItem02Bmp + 16);  // 0x005c63c0; 0x005feca4
    if (!g_bNewUI) {
        load(1, 0);   // 0x0046a1b6
    }
}
