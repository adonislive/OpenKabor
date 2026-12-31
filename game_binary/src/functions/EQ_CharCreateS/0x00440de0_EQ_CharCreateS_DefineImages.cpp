#include "EQ_CreateBS.h"
#include "CDisplay.h"
// 0x00440de0 EQ_CharCreateS_DefineImages
// Mac (__ZN14EQ_CharCreateS12DefineImagesEv) and PPC (DefineImages__14EQ_CharCreateSFv) name it: the class's own slot-4
// virtual, as EQ_Bag's and EQ_Book's DefineImages (both the shared empty 0x0043fd0c); ours:
// InitializeCharacterCreationRectangles. Caller: the constructor 0x0043fdd4.
// Pattern twin: 0x0044b668 EQ_CreateBS::DefineImages (dllimport SetRect + struct frame)
// Struct frame forces yPos/loopCounter to memory ([-8]/[-4]); short counters win EBX.

#include "EQ_Overlay.h"
struct tagRECT { long left; long top; long right; long bottom; };
typedef tagRECT RECT;

extern "C" __declspec(dllimport) int __stdcall SetRect(RECT* lprc, int xLeft, int yTop, int xRight, int yBottom);



struct Frame {
    RECT rect;           // [-0x18]
    int yPos;            // [-0x08]
    int loopCounter;     // [-0x04]
};

#include "EQ_CharCreateS.h"
void EQ_CharCreateS::DefineImages()   // 0x00440de0
{
    Frame f;
    short buttonIndex;
    short index;

    if (g_pDisplay->BmpWad[5] != 0) {
        if (g_pCreateBS != 0 && g_pCreateBS->OverlayHandle != 0) {
            f.loopCounter = 0;
            f.yPos = 0;
            do {
                SetRect(&f.rect, 299, f.yPos, 0x186, f.yPos + 0x1b);
                AddImage(f.loopCounter + 0x1e, g_pCreateBS->OverlayHandle, (int*)(&f.rect)); // 0x0046a2e4
                f.loopCounter++;
                f.yPos += 0x1d;
            } while ((short)f.loopCounter < 9);
            SetRect(&f.rect, 299, 0x105, 0x186, 0x120);
            AddImage(0x45, g_pCreateBS->OverlayHandle, (int*)(&f.rect)); // 0x0046a2e4
            SetRect(&f.rect, 299, 0x122, 0x186, 0x13d);
            AddImage(0x27, g_pCreateBS->OverlayHandle, (int*)(&f.rect)); // 0x0046a2e4
            SetRect(&f.rect, 299, 0x13f, 0x186, 0x15a);
            AddImage(0x28, g_pCreateBS->OverlayHandle, (int*)(&f.rect)); // 0x0046a2e4
            SetRect(&f.rect, 299, 0x15c, 0x186, 0x177);
            AddImage(0x3a, g_pCreateBS->OverlayHandle, (int*)(&f.rect)); // 0x0046a2e4
            SetRect(&f.rect, 299, 0x179, 0x186, 0x194);
            AddImage(0x29, g_pCreateBS->OverlayHandle, (int*)(&f.rect)); // 0x0046a2e4
            SetRect(&f.rect, 0x186, 0, 0x1e1, 0x1b);
            AddImage(0x2b, g_pCreateBS->OverlayHandle, (int*)(&f.rect)); // 0x0046a2e4
            SetRect(&f.rect, 0x186, 0x1d, 0x1e1, 0x38);
            AddImage(0x3b, g_pCreateBS->OverlayHandle, (int*)(&f.rect)); // 0x0046a2e4
            f.loopCounter = 1;
            f.yPos = 0x3a;
            do {
                SetRect(&f.rect, 0x186, f.yPos, 0x1e1, f.yPos + 0x1b);
                AddImage(f.loopCounter + 0x2b, g_pCreateBS->OverlayHandle, (int*)(&f.rect)); // 0x0046a2e4
                f.loopCounter++;
                f.yPos += 0x1d;
            } while ((short)f.loopCounter < 0xd);
            SetRect(&f.rect, 0x186, 0x196, 0x1e1, 0x1b1);
            AddImage(0x2a, g_pCreateBS->OverlayHandle, (int*)(&f.rect)); // 0x0046a2e4
        }
        SetRect(&f.rect, 0x76, 0x15, 0x83, 0x23);
        AddImage(0x38, OverlayHandle, (int*)(&f.rect)); // 0x0046a2e4
        SetRect(&f.rect, 0x85, 0x14, 0x94, 0x23);
        AddImage(0x39, OverlayHandle, (int*)(&f.rect)); // 0x0046a2e4
        SetRect(&f.rect, 0x76, 0x140, 0xb2, 0x15c);
        AddImage(0x3c, OverlayHandle, (int*)(&f.rect)); // 0x0046a2e4
        SetRect(&f.rect, 0x76, 0x123, 0xb2, 0x13f);
        AddImage(0x3d, OverlayHandle, (int*)(&f.rect)); // 0x0046a2e4
        SetRect(&f.rect, 0x75, 0x30, 0x94, 0x4f);
        AddImage(0x3e, OverlayHandle, (int*)(&f.rect)); // 0x0046a2e4
        SetRect(&f.rect, 0x95, 0x30, 0xb4, 0x4f);
        AddImage(0x3f, OverlayHandle, (int*)(&f.rect)); // 0x0046a2e4
        SetRect(&f.rect, 0x75, 0x50, 0x94, 0x6f);
        AddImage(0x40, OverlayHandle, (int*)(&f.rect)); // 0x0046a2e4
        SetRect(&f.rect, 0x95, 0x50, 0xb4, 0x6f);
        AddImage(0x41, OverlayHandle, (int*)(&f.rect)); // 0x0046a2e4
        SetRect(&f.rect, 0x76, 0xaa, 0xb2, 0xc6);
        AddImage(0x42, OverlayHandle, (int*)(&f.rect)); // 0x0046a2e4
        SetRect(&f.rect, 0x76, 0xc7, 0xb2, 0xe3);
        AddImage(0x43, OverlayHandle, (int*)(&f.rect)); // 0x0046a2e4
        SetRect(&f.rect, 0x76, 0xe4, 0xb2, 0x100);
        AddImage(0x44, OverlayHandle, (int*)(&f.rect)); // 0x0046a2e4
        SetRect(&f.rect, 0x87, 0x10c, 0x99, 0x117);
        AddImage(0x55, OverlayHandle, (int*)(&f.rect)); // 0x0046a2e4
        SetRect(&f.rect, 0x75, 0x10c, 0x87, 0x117);
        AddImage(0x56, OverlayHandle, (int*)(&f.rect)); // 0x0046a2e4
        SetRect(&f.rect, 0x75, 0x117, 0x80, 0x123);
        AddImage(0x57, OverlayHandle, (int*)(&f.rect)); // 0x0046a2e4
        SetRect(&f.rect, 0, 0, 0x280, 0x1e0);
        AddImage(0x5a, OverlayHandle, (int*)(&f.rect)); // 0x0046a2e4
        SetRect(&f.rect, 0x75, 0x50, 0x95, 0x70);
        AddImage(0x5b, OverlayHandle, (int*)(&f.rect)); // 0x0046a2e4
        SetRect(&f.rect, 0x95, 0x50, 0xb5, 0x70);
        AddImage(0x5c, OverlayHandle, (int*)(&f.rect)); // 0x0046a2e4
        SetRect(&f.rect, 0x75, 0x30, 0x95, 0x50);
        AddImage(0x5d, OverlayHandle, (int*)(&f.rect)); // 0x0046a2e4
        SetRect(&f.rect, 0x95, 0x30, 0xb5, 0x50);
        AddImage(0x5e, OverlayHandle, (int*)(&f.rect)); // 0x0046a2e4
        SetRect(&f.rect, 0x76, 0x70, 0xb2, 0x8c);
        AddImage(0x5f, OverlayHandle, (int*)(&f.rect)); // 0x0046a2e4
        SetRect(&f.rect, 0x8b, 0x15d, 0x95, 0x16f);
        AddImage(0x60, OverlayHandle, (int*)(&f.rect)); // 0x0046a2e4
        SetRect(&f.rect, 0x95, 0x15d, 0x9f, 0x16f);
        AddImage(0x61, OverlayHandle, (int*)(&f.rect)); // 0x0046a2e4
        SetRect(&f.rect, 0xa5, 0x14, 0xb5, 0x24);
        AddImage(0x62, OverlayHandle, (int*)(&f.rect)); // 0x0046a2e4
        SetRect(&f.rect, 0x95, 0x14, 0xa5, 0x24);
        AddImage(0x63, OverlayHandle, (int*)(&f.rect)); // 0x0046a2e4
        SetRect(&f.rect, 0x76, 0xaa, 0xb2, 0xc6);
        AddImage(0xa, OverlayHandle, (int*)(&f.rect)); // 0x0046a2e4
        SetRect(&f.rect, 0x76, 0x16f, 0xb2, 0x18b);
        AddImage(0xb, OverlayHandle, (int*)(&f.rect)); // 0x0046a2e4
        SetRect(&f.rect, 0xb3, 0x70, 0xef, 0x8c);
        AddImage(0x1, OverlayHandle, (int*)(&f.rect)); // 0x0046a2e4
        SetRect(&f.rect, 0xb3, 0xaa, 0xef, 0xc6);
        AddImage(0x2, OverlayHandle, (int*)(&f.rect)); // 0x0046a2e4
        SetRect(&f.rect, 0xb3, 0x8d, 0xef, 0xa9);
        AddImage(0x3, OverlayHandle, (int*)(&f.rect)); // 0x0046a2e4
        SetRect(&f.rect, 0xb3, 0xc7, 0xef, 0xe3);
        AddImage(0x4, OverlayHandle, (int*)(&f.rect)); // 0x0046a2e4
        SetRect(&f.rect, 0xb3, 0x11e, 0xef, 0x13a);
        AddImage(0x5, OverlayHandle, (int*)(&f.rect)); // 0x0046a2e4
        SetRect(&f.rect, 0xb3, 0x13b, 0xef, 0x157);
        AddImage(0x6, OverlayHandle, (int*)(&f.rect)); // 0x0046a2e4
        SetRect(&f.rect, 0xb3, 0x101, 0xef, 0x11d);
        AddImage(0x7, OverlayHandle, (int*)(&f.rect)); // 0x0046a2e4
    } else {
        buttonIndex = 0;
        f.yPos = 0x14;
        do {
            SetRect(&f.rect, 0x76, f.yPos, 0xd1, f.yPos + 0x1b);
            AddImage(buttonIndex + 0x1e, OverlayHandle, (int*)(&f.rect)); // 0x0046a2e4
            f.yPos += 0x1d;
            buttonIndex++;
        } while (buttonIndex < 0xd);
        index = 0;
        if (g_pDisplay->BmpWad[2] != 0 && g_pCreateBS != 0 && g_pCreateBS->OverlayHandle != 0) {
            SetRect(&f.rect, 0x5e, 0xa5, 0xb9, 0xc0);
            AddImage(0x45, g_pCreateBS->OverlayHandle, (int*)(&f.rect)); // 0x0046a2e4
        }
        f.yPos = 0x14;
        do {
            SetRect(&f.rect, 0x119, f.yPos, 0x174, f.yPos + 0x1b);
            AddImage(index + 0x2b, OverlayHandle, (int*)(&f.rect)); // 0x0046a2e4
            f.yPos += 0x1d;
            index++;
        } while (index < 0xd);
        SetRect(&f.rect, 0xd3, 0x15, 0xe0, 0x23);
        AddImage(0x38, OverlayHandle, (int*)(&f.rect)); // 0x0046a2e4
        SetRect(&f.rect, 0xe2, 0x14, 0xf1, 0x23);
        AddImage(0x39, OverlayHandle, (int*)(&f.rect)); // 0x0046a2e4
        SetRect(&f.rect, 0xf2, 0x14, 0x101, 0x23);
        AddImage(0x3a, OverlayHandle, (int*)(&f.rect)); // 0x0046a2e4
        SetRect(&f.rect, 0x102, 0x14, 0x111, 0x23);
        AddImage(0x3b, OverlayHandle, (int*)(&f.rect)); // 0x0046a2e4
        SetRect(&f.rect, 0xd3, 0x140, 0x10f, 0x15c);
        AddImage(0x3c, OverlayHandle, (int*)(&f.rect)); // 0x0046a2e4
        SetRect(&f.rect, 0xd3, 0x123, 0x10f, 0x13f);
        AddImage(0x3d, OverlayHandle, (int*)(&f.rect)); // 0x0046a2e4
        SetRect(&f.rect, 0xd2, 0x30, 0xf1, 0x4f);
        AddImage(0x3e, OverlayHandle, (int*)(&f.rect)); // 0x0046a2e4
        SetRect(&f.rect, 0xf2, 0x30, 0x111, 0x4f);
        AddImage(0x3f, OverlayHandle, (int*)(&f.rect)); // 0x0046a2e4
        SetRect(&f.rect, 0xd2, 0x50, 0xf1, 0x6f);
        AddImage(0x40, OverlayHandle, (int*)(&f.rect)); // 0x0046a2e4
        SetRect(&f.rect, 0xf2, 0x50, 0x111, 0x6f);
        AddImage(0x41, OverlayHandle, (int*)(&f.rect)); // 0x0046a2e4
        SetRect(&f.rect, 0xd3, 0xaa, 0x10f, 0xc6);
        AddImage(0x42, OverlayHandle, (int*)(&f.rect)); // 0x0046a2e4
        SetRect(&f.rect, 0xd3, 0xc7, 0x10f, 0xe3);
        AddImage(0x43, OverlayHandle, (int*)(&f.rect)); // 0x0046a2e4
        SetRect(&f.rect, 0xd3, 0xe4, 0x10f, 0x100);
        AddImage(0x44, OverlayHandle, (int*)(&f.rect)); // 0x0046a2e4
        SetRect(&f.rect, 0xe4, 0x10c, 0xf6, 0x117);
        AddImage(0x55, OverlayHandle, (int*)(&f.rect)); // 0x0046a2e4
        SetRect(&f.rect, 0xd2, 0x10c, 0xe4, 0x117);
        AddImage(0x56, OverlayHandle, (int*)(&f.rect)); // 0x0046a2e4
        SetRect(&f.rect, 0xd2, 0x117, 0xdd, 0x123);
        AddImage(0x57, OverlayHandle, (int*)(&f.rect)); // 0x0046a2e4
        SetRect(&f.rect, 0, 0, 0x280, 0x1e0);
        AddImage(0x5a, OverlayHandle, (int*)(&f.rect)); // 0x0046a2e4
        SetRect(&f.rect, 0xd2, 0x50, 0xf2, 0x70);
        AddImage(0x5b, OverlayHandle, (int*)(&f.rect)); // 0x0046a2e4
        SetRect(&f.rect, 0xf2, 0x50, 0x112, 0x70);
        AddImage(0x5c, OverlayHandle, (int*)(&f.rect)); // 0x0046a2e4
        SetRect(&f.rect, 0xd2, 0x30, 0xf2, 0x50);
        AddImage(0x5d, OverlayHandle, (int*)(&f.rect)); // 0x0046a2e4
        SetRect(&f.rect, 0xf2, 0x30, 0x112, 0x50);
        AddImage(0x5e, OverlayHandle, (int*)(&f.rect)); // 0x0046a2e4
        SetRect(&f.rect, 0xd3, 0x70, 0x10f, 0x8c);
        AddImage(0x5f, OverlayHandle, (int*)(&f.rect)); // 0x0046a2e4
        SetRect(&f.rect, 0xe8, 0x15d, 0xf2, 0x16f);
        AddImage(0x60, OverlayHandle, (int*)(&f.rect)); // 0x0046a2e4
        SetRect(&f.rect, 0xf2, 0x15d, 0xfe, 0x16f);
        AddImage(0x61, OverlayHandle, (int*)(&f.rect)); // 0x0046a2e4
        SetRect(&f.rect, 0x102, 0x14, 0x112, 0x24);
        AddImage(0x62, OverlayHandle, (int*)(&f.rect)); // 0x0046a2e4
        SetRect(&f.rect, 0xf2, 0x14, 0x102, 0x24);
        AddImage(0x63, OverlayHandle, (int*)(&f.rect)); // 0x0046a2e4
        SetRect(&f.rect, 0xd3, 0xaa, 0x10f, 0xc6);
        AddImage(0xa, OverlayHandle, (int*)(&f.rect)); // 0x0046a2e4
        SetRect(&f.rect, 0xd3, 0x16f, 0x10f, 0x18b);
        AddImage(0xb, OverlayHandle, (int*)(&f.rect)); // 0x0046a2e4
    }
}
