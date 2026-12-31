
// 0x004486dd EQ_CharSelS_DefineImages
// Mac (__ZN11EQ_CharSelS12DefineImagesEv) and PPC (DefineImages__11EQ_CharSelSFv) name it: the class's own slot-4
// virtual, as EQ_Bag's and EQ_Book's DefineImages (both the shared empty 0x0043fd0c); ours:
// RegisterCharacterSelectionOverlayElements. Caller: the constructor 0x0044835e.

#include "EQ_Overlay.h"
struct tagRECT { long left; long top; long right; long bottom; };
typedef tagRECT RECT;

extern "C" __declspec(dllimport) int __stdcall SetRect(RECT* lprc, int xLeft, int yTop, int xRight, int yBottom);


#include "EQ_CharSelS.h"
void EQ_CharSelS::DefineImages()   // 0x004486dd
{
    RECT rect;
    SetRect(&rect, 0x30, 0x30, 0x133, 0x53);
    AddImage(0x14, OverlayHandle, (int*)(&rect)); // 0x0046a2e4
    SetRect(&rect, 0x30, 0x5f, 0x133, 0x82);
    AddImage(0x15, OverlayHandle, (int*)(&rect)); // 0x0046a2e4
    SetRect(&rect, 0x30, 0x8e, 0x133, 0xb1);
    AddImage(0x16, OverlayHandle, (int*)(&rect)); // 0x0046a2e4
    SetRect(&rect, 0x30, 0xbd, 0x133, 0xe0);
    AddImage(0x17, OverlayHandle, (int*)(&rect)); // 0x0046a2e4
    SetRect(&rect, 0x30, 0xec, 0x133, 0x10f);
    AddImage(0x18, OverlayHandle, (int*)(&rect)); // 0x0046a2e4
    SetRect(&rect, 0x165, 0x1b, 0x1c0, 0x36);
    AddImage(0x19, OverlayHandle, (int*)(&rect)); // 0x0046a2e4
    SetRect(&rect, 0x165, 0x38, 0x1a0, 0x53);
    AddImage(0x1a, OverlayHandle, (int*)(&rect)); // 0x0046a2e4
    SetRect(&rect, 0x165, 0x55, 0x1a0, 0x70);
    AddImage(0x1b, OverlayHandle, (int*)(&rect)); // 0x0046a2e4
    SetRect(&rect, 0x164, 0x72, 0x16c, 0x82);
    AddImage(0x1c, OverlayHandle, (int*)(&rect)); // 0x0046a2e4
    SetRect(&rect, 0x164, 0x82, 0x16c, 0x92);
    AddImage(0x1d, OverlayHandle, (int*)(&rect)); // 0x0046a2e4
    SetRect(&rect, 0x164, 0x92, 0x16c, 0xa2);
    AddImage(0x13, OverlayHandle, (int*)(&rect)); // 0x0046a2e4
}
