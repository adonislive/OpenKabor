/* 0x1001e0b0 t3dRestoreSystemColors: undoes t3dReplaceSystemColors 0x1001e000, if it did something. Gives 0. */
#include "Palette.h"

extern int systemColorElements[19];    /* 0x100db104 which colors (COLOR_...) */
extern COLORREF savedSystemColors[19];    /* 0x10208958 what they were */
extern int systemColorsReplaced;    /* 0x102089a4 1: they are replaced now */

int __cdecl t3dRestoreSystemColors(void)   /* 0x1001e0b0 */
{
    HDC dc;

    if (systemColorsReplaced) {
        dc = GetDC(0);
        SetSystemPaletteUse(dc, SYSPAL_STATIC);
        ReleaseDC(0, dc);
        SetSysColors(19, systemColorElements, savedSystemColors);
        systemColorsReplaced = 0;
    }
    return 0;
}
