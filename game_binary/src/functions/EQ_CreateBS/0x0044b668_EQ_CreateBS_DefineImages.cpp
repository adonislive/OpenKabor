#include "CDisplay.h"

// 0x0044b668 EQ_CreateBS_DefineImages
// Mac (__ZN11EQ_CreateBS12DefineImagesEv) and PPC (DefineImages__11EQ_CreateBSFv) name it: the class's own slot-4
// virtual, as EQ_Bag's and EQ_Book's DefineImages (both the shared empty 0x0043fd0c); ours:
// RegisterOverlayElementsForCharacterCreation. Caller: the constructor 0x0044b587.
// Use dllimport SetRect to let compiler manage register allocation.

#include "EQ_Overlay.h"
struct tagRECT { long left; long top; long right; long bottom; };
typedef tagRECT RECT;

extern "C" __declspec(dllimport) int __stdcall SetRect(RECT* lprc, int xLeft, int yTop, int xRight, int yBottom);


struct LocalFrame_b668 {
    RECT rect;
    int yPos;
};

#include "EQ_CreateBS.h"
void EQ_CreateBS::DefineImages()   // 0x0044b668
{
    LocalFrame_b668 f;
    if (g_pDisplay->BmpWad[5]) {
        SetRect(&f.rect, 1, 0, 0x5c, 0x1b);
        AddImage(0x46, OverlayHandle, (int*)(&f.rect)); // 0x0046a2e4
        SetRect(&f.rect, 1, 0x1d, 0x5c, 0x38);
        AddImage(0x54, OverlayHandle, (int*)(&f.rect)); // 0x0046a2e4
        f.yPos = 0x3a;
        short i = 1;
        do {
            SetRect(&f.rect, 1, f.yPos, 0x5c, f.yPos + 0x1b);
            AddImage(i + 0x46, OverlayHandle, (int*)(&f.rect)); // 0x0046a2e4
            f.yPos += 0x1d;
            i++;
        } while (i < 14);
    } else {
        short i = 0;
        int yPos = 0;
        do {
            SetRect(&f.rect, 1, yPos, 0x5c, yPos + 0x1b);
            AddImage(i + 0x46, OverlayHandle, (int*)(&f.rect)); // 0x0046a2e4
            i++;
            yPos += 0x1d;
        } while (i < 14);
    }
}
