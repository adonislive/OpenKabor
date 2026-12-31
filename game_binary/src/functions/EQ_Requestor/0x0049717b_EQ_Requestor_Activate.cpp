#include "EQ_Overlay.h"
#include "EQMisc.h"   // g_viewport_left / top / right / bottom

extern "C" __declspec(dllimport) int __stdcall SetRect(void*, int, int, int, int); // 0x005e32b0 SetRect


#include "EQ_Requestor.h"

// 0x0049717b
void EQ_Requestor::Activate()   // 0x0049717b (EQ_Overlay slot 1)
{
    Active = 1;
    DelButtons(); // 0x0046a4a6
    Buttons = 0;

    int a = g_viewport_left;
    int b = g_viewport_right;
    int left = (b - a) / 2 + a - 0x63;

    int c = g_viewport_top;
    int d = g_viewport_bottom;
    int top = (d - c) / 2 + c - 0x3a;

    SetRect(DestRect, left, top, left + 0xc8, top + 0x96); // 0x005e32b0

    int by = DestRect[1] + 0x54;
    int t65 = by + 0x11;
    int yesLeft = DestRect[0] + 0x10;
    SetRect(YesRect, yesLeft, by, yesLeft + 0x2e, t65); // 0x005e32b0
    AddButton(0, YesRect, -1, -1, 0, 0); // 0x0046a401

    int noLeft = DestRect[0] + 0x87;
    SetRect(NoRect, noLeft, by, noLeft + 0x2e, t65); // 0x005e32b0
    AddButton(1, NoRect, -1, -1, 0, 0); // 0x0046a401
}
