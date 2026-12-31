
// 0x0044bbd1 EQ_DragItem_DefineImages
// Mac (__ZN11EQ_DragItem12DefineImagesEv) and PPC (DefineImages__11EQ_DragItemFv) name it; ours was
// RegisterDragItemOverlayElements. The class's own virtual (slot 4): it registers the overlay's six images, ids 0xc8-0xcd,
// each with its rect. Caller: the constructor 0x0044bafa.
// Twin: 0x004486dd EQ_CharSelS::DefineImages (identical pattern)

#include "EQ_Overlay.h"
struct tagRECT { long left; long top; long right; long bottom; };
typedef tagRECT RECT;

extern "C" __declspec(dllimport) int __stdcall SetRect(RECT* lprc, int xLeft, int yTop, int xRight, int yBottom);

#include "EQ_DragItem.h"
void EQ_DragItem::DefineImages()   // 0x0044bbd1
{
    RECT rect;
    SetRect(&rect, 0x258, 0x118, 0x263, 0x12c);
    AddImage(0xc8, OverlayHandle, (int*)(&rect)); // 0x0046a2e4
    SetRect(&rect, 0x258, 0x140, 0x26f, 0x154);
    AddImage(0xc9, OverlayHandle, (int*)(&rect)); // 0x0046a2e4
    SetRect(&rect, 0x258, 0x168, 0x26f, 0x17c);
    AddImage(0xca, OverlayHandle, (int*)(&rect)); // 0x0046a2e4
    SetRect(&rect, 0x258, 0x190, 0x26f, 0x1a4);
    AddImage(0xcb, OverlayHandle, (int*)(&rect)); // 0x0046a2e4
    SetRect(&rect, 0x258, 0x1b8, 0x26f, 0x1cc);
    AddImage(0xcc, OverlayHandle, (int*)(&rect)); // 0x0046a2e4
    SetRect(&rect, 0x230, 0x1b8, 0x247, 0x1cc);
    AddImage(0xcd, OverlayHandle, (int*)(&rect)); // 0x0046a2e4
}
