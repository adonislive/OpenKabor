// COMPILE_FLAGS: /O2
/* The bitmaps' data; the section name gives each one its address. */
#include "Bminfo.h"

extern "C" {
int g_iTextureQuality = 1;                                  /* 0x100da1a8: TextureQuality of eqclient.ini; name as in the Mac symbols */
#pragma bss_seg(".datz$10103808")
LoadedD3DT8 s_aLoadedD3DT8[0x4000];                     /* 0x10103808: the textures on the card */
#pragma bss_seg(".datz$10203808")
T3DDetailPalette g_DetailPaletteInfo[16];                   /* 0x10203808: the detail palettes; name as in the Mac symbols */
#pragma bss_seg(".datz$10208948")
int g_iDetailPaletteInfo;                                   /* 0x10208948: how many of g_DetailPaletteInfo are used */
#pragma bss_seg(".datz$1020894c")
int s_iMaxLoadedD3DT8s;                                   /* 0x1020894c: how many of s_aLoadedD3DT8 are used, free places among them */
#pragma bss_seg()
}
