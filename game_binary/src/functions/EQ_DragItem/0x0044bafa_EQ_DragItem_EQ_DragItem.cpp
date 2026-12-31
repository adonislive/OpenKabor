// 0x0044bafa EQ_DragItem_EQ_DragItem
// SEH-frame constructor: parent EQ_Overlay has non-trivial dtor (non-virtual)

typedef int (__stdcall *SetRectFn)(void*, int, int, int, int);
typedef int (__stdcall *CopyRectFn)(void*, void*);
extern "C" __declspec(dllimport) int __stdcall SetRect(void*, int, int, int, int); // 0x005e32b0 SetRect
extern "C" __declspec(dllimport) int __stdcall CopyRect(void*, void*); // 0x005e32ac CopyRect
extern "C" char* __cdecl strcpy(char*, const char*);
extern "C" unsigned char g_0x008092d8;

#include "EQ_DragItem.h"   // on the header class
#include "EQMisc.h"   // g_bNewUI

// 0x0044bafa EQ_DragItem_EQ_DragItem
EQ_DragItem::EQ_DragItem()   // the compiler calls EQ_Overlay() and stores the vtable (0x005e775c)
{
    SetRectFn setRect = SetRect; // 0x005e32b0
    Active = 0;
    Buttons = 0;
    setRect(DestRect, 0, 0, 0x280, 0x1e0);
    setRect(SourceRect, 0, 0, 0x280, 0x1e0);
    strcpy(ResourceFile, "Overlays.t3d");   // 0x005fea70
    strcpy(BitmapFile, "DragItem01.bmp");   // 0x005fec84
    CopyRectFn copyRect = CopyRect; // 0x005e32ac
    copyRect(PreviousRect, DestRect);
    copyRect(LastRect, DestRect);
    if (!g_bNewUI) {
        load(1, 0);
    }
    EQ_DragItem::DefineImages();   // 0x0044bbd1; qualified: a direct call, as eqgame's (the method is virtual now)
}
