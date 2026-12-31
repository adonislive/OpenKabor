/* 0x10080630 GetDetailPaletteInfo: gives the address of the detail palettes and how many of them are used (T3DDetailPalette in T3dbminfo.h: the
   finer textures that are drawn over one texture, and which of them goes where). */
#include "T3dbminfo.h"

extern T3DDetailPalette g_DetailPaletteInfo[16];    /* 0x10203808 */
extern int g_iDetailPaletteInfo;                    /* 0x10208948 */

void GetDetailPaletteInfo(T3DDetailPalette** palettes, int* count)
{
    *count = g_iDetailPaletteInfo;
    *palettes = g_DetailPaletteInfo;
}
