#include "CDisplay.h"

// 0x00437394 GetUserColor
// Mac (__Z12GetUserColori) and PPC (GetUserColor__Fi); ours: convertColorIndex (the label had EQ::convertColorIndex).
// Index to colour: above 0xff it is the user-defined colour (CDisplay::GetUserDefinedColor 0x004aa2c1, index - 0x100),
// else a fixed colour. Callers: CEditWnd::DrawMultiline 0x005a2c00, CStmlWnd::DrawInRect 0x005862d0.
// One of the Suite_EQ module's free functions.

#pragma optimize("y", off)
extern "C" unsigned int __cdecl GetUserColor(int colorIndex)   // 0x00437394
{
    if (colorIndex > 0xff) {
        colorIndex = (int)CDisplay::GetUserDefinedColor(colorIndex - 0x100); // 0x004aa2c1
        if (colorIndex == 0) {
            colorIndex = 0xf0f0f0;
        }
        return ((unsigned int)colorIndex & 0xff00)
             | (((unsigned int)colorIndex >> 16) & 0xff)
             | (((unsigned int)colorIndex | 0xffffff00) << 16);
    }

    switch (colorIndex) {
    case 0:
        return 0xfff0f0f0;
    case 2:
        return 0xff008000;
    case 4:
        return 0xff000080;
    case 5:
        return 0xfff000f0;
    case 6:
        return 0xff808080;
    case 7:
        return 0xffe0e0e0;
    case 10:
        return 0xfff0f0f0;
    case 12:
        return 0xffa0a0a0;
    case 13:
        return 0xfff00000;
    case 14:
        return 0xff00f000;
    case 15:
        return 0xfff0f000;
    case 16:
        return 0xff0000f0;
    case 18:
        return 0xff00f0f0;
    case 20:
        return 0xff000000;
    default:
        return 0xff606060;
    }
}
