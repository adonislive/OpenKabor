/* COMPILE_FLAGS: /O2 */
/* The palettes' data: the system colors t3dReplaceSystemColors 0x1001e000 changes. They follow each other; data_names.csv has the first. */
#include <windows.h>

int systemColorElements[19] = {             /* 0x100db104: which colors */
    COLOR_ACTIVEBORDER, COLOR_ACTIVECAPTION, COLOR_APPWORKSPACE, COLOR_BACKGROUND, COLOR_BTNFACE, COLOR_BTNSHADOW,
    COLOR_BTNTEXT, COLOR_CAPTIONTEXT, COLOR_GRAYTEXT, COLOR_HIGHLIGHT, COLOR_HIGHLIGHTTEXT, COLOR_INACTIVEBORDER,
    COLOR_INACTIVECAPTION, COLOR_MENU, COLOR_MENUTEXT, COLOR_SCROLLBAR, COLOR_WINDOW, COLOR_WINDOWFRAME, COLOR_WINDOWTEXT,
};
COLORREF replacementColors[19] = {          /* 0x100db150: what they become */
    0x00000000, 0x00FFFFFF, 0x00FFFFFF, 0x00FFFFFF, 0x00FFFFFF, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00FFFFFF, 0x00FFFFFF,
    0x00FFFFFF, 0x00FFFFFF, 0x00000000, 0x00FFFFFF, 0x00FFFFFF, 0x00000000, 0x00000000,
};
#pragma bss_seg(".datz$10208958")
COLORREF savedSystemColors[19];             /* 0x10208958: what they were */
#pragma bss_seg(".datz$102089a4")
int systemColorsReplaced;                   /* 0x102089a4: 1: they are replaced now */
#pragma bss_seg(".datz$102089a8")
int systemColorsSaved;                      /* 0x102089a8: 1: savedSystemColors is filled */
#pragma bss_seg()
