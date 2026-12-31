#include "EQ_CharSelS.h"
#include <string.h>  // strcpy (the real C runtime header)
// V1 - Apply 0x0044b668 discovery: __declspec(dllimport) for SetRect
// instead of explicit g_0x005e32b0 cast/cache.

extern "C" char g_0x0062ffe0[]; // EmptyStringValue
extern "C" unsigned char g_0x008092d8; // is_new_ui

extern "C" __declspec(dllimport) int __stdcall SetRect(int*, int, int, int, int);

// 0x00497293 EQ_Requestor2_EQ_Requestor2
#include "EQ_Overlay.h"

#include "EQ_Requestor2.h"
#include "EQMisc.h"   // g_bNewUI

// 0x00497293
EQ_Requestor2::EQ_Requestor2()
{
    Active = 0;
    Buttons = 0;
    NeedsFullRedraw = 0;
    Unknown0A6 = 0;
    Unknown0A8 = 0;
    strcpy(Text, g_0x0062ffe0);  // 0x005c63c0
    strcpy(Unknown1B1, g_0x0062ffe0);  // 0x005c63c0

    Unknown0B0 = 0;
    ExpireTime = 0;
    SetRect(DestRect, 0, 0, 0x280, 0x1e0);
    SetRect(SourceRect, 0, 0, 0x280, 0x1e0);
    strcpy(ResourceFile, "Overlays.t3d");  // 0x005c63c0; 0x005fea70
    strcpy(BitmapFile, "optionscr1.bmp");  // 0x005c63c0; 0x00600eec
    if (!g_bNewUI) {
        load(1, g_pCharSelS->OverlayHandle);
    }
    Unknown0A6 = (char)0xff;
    PressedButton = (short)0xffff;

    IgnoreBounds = 0;
    MouseDown = 0;
    SetRect(YesRect, 0x97, 0x86, 0xc5, 0x97);
    SetRect(NoRect, 0x10e, 0x86, 0x13c, 0x97);

    AddButton(0, YesRect, -1, -1, 0, 0); // 0x0046a401
    AddButton(1, NoRect, -1, -1, 0, 0); // 0x0046a401
}
