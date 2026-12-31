/* 0x1001e000 t3dReplaceSystemColors: in 256-color mode, 19 of the colors Windows draws with become black or white, and the system
   keeps only two colors of the screen's palette. What they were is noted the first time only. Gives 0. */
#include "Palette.h"

extern int systemColorElements[19];    /* 0x100db104 which colors (COLOR_...) */
extern COLORREF replacementColors[19];    /* 0x100db150 what they become */
extern COLORREF savedSystemColors[19];    /* 0x10208958 what they were */
extern int systemColorsReplaced;    /* 0x102089a4 1: they are replaced now */
extern int systemColorsSaved;    /* 0x102089a8 1: savedSystemColors is filled */

int __cdecl t3dReplaceSystemColors(void)   /* 0x1001e000 */
{
    HDC dc = GetDC(0);
    int* from;
    COLORREF* to;

    if (GetSystemPaletteUse(dc) == SYSPAL_STATIC) {
        if (GetDeviceCaps(dc, PLANES) * GetDeviceCaps(dc, BITSPIXEL) == 8) {
            if (!systemColorsSaved) {
                for (to = savedSystemColors, from = systemColorElements; from < &systemColorElements[19]; )
                    *to++ = GetSysColor(*from++);
                systemColorsSaved = 1;
            }
            SetSystemPaletteUse(dc, SYSPAL_NOSTATIC);
            SetSysColors(19, systemColorElements, replacementColors);
            systemColorsReplaced = 1;
        }
    }
    ReleaseDC(0, dc);
    return 0;
}
