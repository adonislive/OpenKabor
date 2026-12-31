/* 0x1000e870 _t3dCleanUpDetailPaletteInfo: lets all detail palettes go: frees their maps, lets go of the textures of the finer bitmaps
   and of the bitmap they lie over, and empties the list. The DLL's own mistake: the records of the finer bitmaps and of the map's stay in
   memory (named as in the Mac and PPC clients, cleanupPaletteResources here before). */
#include "Bminfo.h"

extern "C" void __cdecl _t3dCleanUpDetailPaletteInfo(T3D_WORLD* world)   /* 0x1000e870; both callers hand it the world, nothing here uses it */
{
    int i;
    unsigned int j;

    for (i = 0; i < g_iDetailPaletteInfo; i++) {
        if (g_DetailPaletteInfo[i].map) {
            t3dFreeMemory(g_DetailPaletteInfo[i].map);
            g_DetailPaletteInfo[i].map = 0;
        }
        for (j = 0; j < g_DetailPaletteInfo[i].count; j++) {
            if (g_DetailPaletteInfo[i].details[j].texture) {
                g_DetailPaletteInfo[i].details[j].texture->detail = 0;
                if (g_DetailPaletteInfo[i].details[j].texture->texture) {
                    releaseLoadedTexture(g_DetailPaletteInfo[i].details[j].texture);
                    g_DetailPaletteInfo[i].details[j].texture->texture = 0;
                }
            }
        }
        if (g_DetailPaletteInfo[i].texture->texture) {
            releaseLoadedTexture(g_DetailPaletteInfo[i].texture);
            g_DetailPaletteInfo[i].texture->texture = 0;
        }
    }
    g_iDetailPaletteInfo = 0;
}
