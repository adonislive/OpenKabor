// 0x004aa5aa CDisplay_WriteTextHD2

#include "CDisplay.h"
#include "EQGfx_Dx8.h"   // _imp__t3dDeferTextA

// g_0x004aa5aa  CDisplay_WriteTextHD2
// 0x004aa5aa
short CDisplay::WriteTextHD2(char* text, int x, int y, int colorCode, int fontId)
{
    float pos[3];
    unsigned int color;

    pos[0] = (float)x;
    pos[1] = (float)y;
    pos[2] = 0.0f;

    if (colorCode > 0xff)
    {
        unsigned int c = CDisplay::GetUserDefinedColor(colorCode - 0x100); // 0x004aa2c1
        color = (c & 0xff00) | ((c >> 16) & 0xff) | ((c | 0xffffff00) << 16);
    }
    else
    {
        switch (colorCode)
        {
        case 0:  color = 0xff000000; break;
        case 2:  color = 0xff008000; break;
        case 4:  color = 0xff000080; break;
        case 5:  color = 0xfff000f0; break;
        case 6:  color = 0xff808080; break;
        case 7:  color = 0xffe0e0e0; break;
        case 10: color = 0xfff0f0f0; break;
        case 12: color = 0xffa0a0a0; break;
        case 13: color = 0xfff00000; break;
        case 14: color = 0xff00f000; break;
        case 15: color = 0xfff0f000; break;
        case 16: color = 0xff0000f0; break;
        case 18: color = 0xff00f0f0; break;
        case 20: color = 0xff000000; break;
        default: color = 0xff606060; break;
        }
    }

    _imp__t3dDeferTextA(text, fontId, pos, color, 0);   // 0x007f991c
    return 1;
}
