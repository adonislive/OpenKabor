// 0x0044d572 EQ_DragItem4::EQ_DragItem4
// SEH-frame constructor: parent EQ_Overlay has non-trivial dtor (non-virtual)

typedef int (__stdcall *SetRectFn)(void*, int, int, int, int);
extern "C" __declspec(dllimport) int __stdcall SetRect(void*, int, int, int, int); // 0x005e32b0 SetRect
extern "C" char* __cdecl strcpy(char*, const char*);
extern "C" unsigned char g_0x008092d8;

#include "EQ_DragItem4.h"
#include "EQMisc.h"   // g_bNewUI

// 0x0044d572 EQ_DragItem4_EQ_DragItem4
EQ_DragItem4::EQ_DragItem4()   // the compiler calls EQ_Overlay() and stores the vtable (0x005e7790)
{
    SetRectFn setRect = SetRect; // 0x005e32b0
    Active = 0;
    Buttons = 0;
    setRect(DestRect, 0, 0, 0x280, 0x1e0);
    setRect(SourceRect, 0, 0, 0x280, 0x1e0);
    strcpy(ResourceFile, "Overlays.t3d");   // 0x005fea70
    strcpy(BitmapFile, "DragItem04.bmp");   // 0x005fecb4
    if (!g_bNewUI) {
        load(1, 0);
    }
}
