#include <string.h>  // strcpy (the real C runtime header)
extern int g_0x007989dc;        // tracking flag
extern int g_0x00799734;        // set to 1
// 0x0044835e EQ_CharSelS_EQ_CharSelS (monster, 272 instrs)
// Modeled on EQ_HSlider (0x00497789) overlay-derived ctor twin.

typedef long LONG;
struct tagRECT { LONG left; LONG top; LONG right; LONG bottom; };
typedef struct tagRECT* LPRECT;

extern "C" __declspec(dllimport) int __stdcall SetRect(LPRECT lprc, int xLeft, int yTop, int xRight, int yBottom);  // 0x005e32b0 SetRect
#include "EQMisc.h"   // EqGetTime 0x004f35e0


extern "C" unsigned int g_0x007989d4;   // current time


#include "EQ_CharSelS.h"

// 0x0044835e
EQ_CharSelS::EQ_CharSelS()
{
    // (the compiler's vptr store, ??_7EQ_CharSelS 0x005e76e0)
    g_0x007989dc = 0;
    g_0x007989d4 = ((unsigned int)EqGetTime()); // EqGetTime

    Unknown08C = (short)0xffff;
    ButtonGroup = (short)0xffff;
    PressedButton = (short)0xffff;
    Unknown08E = (short)0xffff;
    SelectedCharacter = (short)0xffff;
    Unknown0A0 = (short)0xffff;
    Unknown0A2 = (short)0xffff;
    IdleCount = 0;
    Active = 1;
    MouseDown = 0;
    EnterWorldRequested = 0;
    QuitRequested = 0;
    CreateRequested = 0;
    DeleteRequested = 0;

    SetRect((LPRECT)DestRect, 0, 0, 0x280, 0x1e0); // 0x005e32b0
    SetRect((LPRECT)SourceRect, 0, 0, 0x280, 0x1e0); // 0x005e32b0
    Buttons = 0;
    strcpy(ResourceFile, "Overlays.t3d");  // 0x005c63c0; 0x005fea70
    strcpy(BitmapFile, "cselect.bmp");  // 0x005c63c0; 0x005feb70

    SetRect((LPRECT)ButtonRects[0], 0x30, 0x30, 0x133, 0x53); // 0x005e32b0
    AddButton(0, ButtonRects[0], -1, -1, 0, 0);   // 0x0046a401
    SetRect((LPRECT)ButtonRects[1], 0x30, 0x5f, 0x133, 0x82); // 0x005e32b0
    AddButton(1, ButtonRects[1], -1, -1, 0, 0);   // 0x0046a401
    SetRect((LPRECT)ButtonRects[2], 0x30, 0x8e, 0x133, 0xb1); // 0x005e32b0
    AddButton(2, ButtonRects[2], -1, -1, 0, 0);   // 0x0046a401
    SetRect((LPRECT)ButtonRects[3], 0x30, 0xbd, 0x133, 0xe0); // 0x005e32b0
    AddButton(3, ButtonRects[3], -1, -1, 0, 0);   // 0x0046a401
    SetRect((LPRECT)ButtonRects[4], 0x30, 0xec, 0x133, 0x10f); // 0x005e32b0
    AddButton(4, ButtonRects[4], -1, -1, 0, 0);   // 0x0046a401
    SetRect((LPRECT)ButtonRects[5], 0x30, 0x11b, 0x133, 0x13e); // 0x005e32b0
    AddButton(5, ButtonRects[5], -1, -1, 0, 0);   // 0x0046a401
    SetRect((LPRECT)ButtonRects[6], 0x30, 0x14a, 0x133, 0x16d); // 0x005e32b0
    AddButton(6, ButtonRects[6], -1, -1, 0, 0);   // 0x0046a401
    SetRect((LPRECT)ButtonRects[7], 0x30, 0x179, 0x133, 0x19c); // 0x005e32b0
    AddButton(7, ButtonRects[7], -1, -1, 0, 0);   // 0x0046a401
    SetRect((LPRECT)ButtonRects[8], 0x30, 0x1ae, 0x8b, 0x1c9); // 0x005e32b0
    AddButton(8, ButtonRects[8], -1, -1, 0, 0);   // 0x0046a401
    SetRect((LPRECT)ButtonRects[9], 0xb1, 0x1ae, 0xec, 0x1c9); // 0x005e32b0
    AddButton(9, ButtonRects[9], -1, -1, 0, 0);   // 0x0046a401
    SetRect((LPRECT)ButtonRects[10], 0xf8, 0x1ae, 0x133, 0x1c9); // 0x005e32b0
    AddButton(10, ButtonRects[10], -1, -1, 0, 0);   // 0x0046a401
    SetRect((LPRECT)ButtonRects[11], 0x23f, 0, 0x280, 0x32); // 0x005e32b0
    AddButton(11, ButtonRects[11], -1, -1, 0, 0);   // 0x0046a401

    int* p = Unknown1E8;
    for (int n = 8; n != 0; n--) {
        *p = 0;
        p++;
    }

    load(1, 0);   // 0x0046a1b6
    EQ_CharSelS::DefineImages();   // qualified: a direct call, as eqgame's (the method is virtual now)   // 0x004486dd
    g_0x00799734 = 1;
}
