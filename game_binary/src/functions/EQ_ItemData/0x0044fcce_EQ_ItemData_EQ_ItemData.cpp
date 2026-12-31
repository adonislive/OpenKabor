// 0x0044fcce EQ_ItemData_EQ_ItemData
#include <string.h>  // strcpy (the real C runtime header)
typedef int (__stdcall *SetRectFn)(void*, int, int, int, int);
extern "C" __declspec(dllimport) int __stdcall SetRect(void*, int, int, int, int); // 0x005e32b0 SetRect
extern "C" unsigned char g_0x008092d8;

#include "EQ_ItemData.h"
#include "EQMisc.h"   // g_bNewUI
extern "C" char strings_ItemLoreBmp[];   // 0x005fecec

// 0x0044fcce
EQ_ItemData::EQ_ItemData()   // the compiler calls EQ_Overlay() and stores the vtable (0x005e77b0)
{
    SetRectFn setRect = SetRect; // 0x005e32b0
    int zero = 0;
    ItemSlot |= (short)0xffff;   // = -1, written as |= (eqgame's or word ptr, 0xffff)
    Active = zero;
    Item = (EQ_Item*)zero;
    *(int*)&Buttons = zero;
    NeedsFullRedraw = zero;
    setRect(DestRect, 0x8c, 0x140, 0x96, 0x190);
    setRect(SourceRect, 0, 0, 0x157, 0x9e);
    strcpy(ResourceFile, "Overlays.t3d");  // 0x005c63c0; 0x005fea70
    strcpy(BitmapFile, strings_ItemLoreBmp);  // 0x005c63c0; 0x005fecec
    if (!g_bNewUI) {
        load(1, 0);   // 0x0046a1b6
    }
    InspectSlot |= (short)0xffff;
    IgnoreBounds = zero;
    RedrawWinOnClose = (char)zero;
}
