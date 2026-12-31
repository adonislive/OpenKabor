#include "CDisplay.h"
// 0x004116b8 CChatManager_GetRGBAFromIndex

#pragma optimize("y", off)
#include "CChatManager.h"
unsigned int CChatManager::GetRGBAFromIndex(short index)   // 0x004116b8
{
    if (index > 0xff) {
        int color = (int)CDisplay::GetUserDefinedColor(index - 0x100); // 0x004aa2c1
        if (color == 0) {
            color = 0xf0f0f0;
        }
        return ((unsigned int)color & 0xff00)
             | (((unsigned int)color >> 16) & 0xff)
             | (((unsigned int)color | 0xffffff00) << 16);
    }

    switch (index) {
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
