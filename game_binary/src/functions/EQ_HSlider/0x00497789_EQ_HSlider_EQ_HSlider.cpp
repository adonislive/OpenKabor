// 0x00497789 EQ_HSlider::EQ_HSlider - t3
// Match the AddButton loop pattern from solved twin EQ_CharCreateS::Activate 0x00440b3d.

#include <string.h>  // strcpy (the real C runtime header)
extern "C" __declspec(dllimport) int __stdcall SetRect(int* lprc, int xLeft, int yTop, int xRight, int yBottom); // 0x005e32b0 SetRect
extern "C" __declspec(dllimport) int __stdcall CopyRect(int* lprcDst, const int* lprcSrc); // 0x005e32ac CopyRect
extern "C" unsigned char g_0x008092d8;

#include "EQ_HSlider.h"
#include "EQ_Button.h"
#include "EQMisc.h"   // g_bNewUI

// 0x00497789 EQ_HSlider_EQ_HSlider (the compiler calls EQ_Overlay() and stores the vtable 0x005e798c)
EQ_HSlider::EQ_HSlider()
{
    PressedButton |= (short)0xffff;
    Active = 0;
    Buttons = 0;
    HouseBankMove = 0;
    Dragging = 0;
    TrackHeld = 0;
    MouseDown = 0;
    Cancelled = 0;
    CoinContainerId = 0;
    Unknown1E0 = 0;

    SetRect(ButtonRects[0], 0xfc,  0x8a,  0x17c, 0xca); // 0x005e32b0
    SetRect(ButtonRects[1], 0x13e, 0x98,  0x16c, 0xa9); // 0x005e32b0
    SetRect(ButtonRects[2], 0x10a, 0xb3,  0x11b, 0xbd); // 0x005e32b0
    SetRect(ButtonRects[3], 0x15d, 0xb3,  0x16f, 0xbd); // 0x005e32b0
    SetRect(ButtonRects[4], 0x153, 0xb2,  0x15d, 0xbd); // 0x005e32b0
    SetRect(ButtonRects[5], 0x113, 0x9b,  0x118, 0xaa); // 0x005e32b0

    short i = 1;
    do {
        AddButton(i, ButtonRects[i], -1, -1, 0, 0);   // 0x0046a401
        i++;
    } while (i < 6);

    AddButton(0, ButtonRects[0], -1, -1, 0, 0);   // 0x0046a401

    strcpy(ResourceFile, "Overlays.t3d");  // 0x005c63c0; 0x005fea70
    strcpy(BitmapFile, "HSlider.bmp");  // 0x005c63c0; 0x006021cc

    SetRect(SourceRect, 0, 0, 0xd8, 0x85); // 0x005e32b0
    CopyRect(DestRect, ButtonRects[0]); // 0x005e32ac

    if (!g_bNewUI) {
        load(1, 0);   // 0x0046a1b6
    }

    SetRect(SourceRect, 0, 0, 0x80, 0x40); // 0x005e32b0


    ThumbRect = 0;
    EQ_Button* it = Buttons;
    while (it != 0) {
        if (it->Id == 4)
            ThumbRect = it->Rect;
        it = it->Next;
    }
}
