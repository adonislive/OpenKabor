// 0x0042a953 COptionsWnd_SyncColorPage
// Our earlier name: GetUserDefinedColor (it reads CDisplay::GetUserDefinedColor 0x004aa2c1). It sets each of the color page's 0x48 UserColor windows
// to its user-defined colour. SyncColorPage is MMOBUGS's name (EQClasses.cpp).
#include "CDisplay.h"
typedef unsigned char BYTE_953;
typedef unsigned short WORD_953;
#include "COptionsWnd.h"
void COptionsWnd::SyncColorPage()   // 0x0042a953
{
    int colorIndex = 0;
    int walkIdx = 0;
    do {
        if (UserColor[walkIdx]) {
            unsigned int color =
                (((BYTE_953)CDisplay::GetUserDefinedColor(colorIndex) | 0xFFFFFF00) << 8 |   // 0x004aa2c1
                 (BYTE_953)(((WORD_953)CDisplay::GetUserDefinedColor(colorIndex)) >> 8)) << 8 |   // 0x004aa2c1
                (BYTE_953)(((unsigned int (__cdecl*)(int))&CDisplay::GetUserDefinedColor)(colorIndex) >> 16);   // 0x004aa2c1 (the caller's unsigned result kept)
            if (color == 0xFF000000)
                color = 0xFFFFFFFF;
            (UserColor[walkIdx])->TextColor = color;
        }
        colorIndex++;
        walkIdx++;
    } while (colorIndex < 0x48);
}
