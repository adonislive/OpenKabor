// COMPILE_FLAGS: /O2
/* The font manager's data; the section name gives each one its address. The lists of what waits to be drawn are in CachedFont_data.cpp. */
#include "FontManager.h"

#pragma bss_seg(".datz$10646548")
int s_iNumDeferredCachedText;               /* 0x10646548: how many texts wait */
#pragma bss_seg(".datz$1064654c")
int s_iNumDeferredCachedNameTagText;        /* 0x1064654c: how many name tags wait */
#pragma bss_seg(".datz$10646550")
CFontManager* g_pFontManager;               /* 0x10646550; this name and the two above are from the Mac symbols */
#pragma bss_seg()

/* unused: nothing in the DLL reads or writes the variables below; each fills the room between its neighbours */
#pragma bss_seg(".datz$10646554")
int g_0x10646554[3];                      /* 0x10646554 */
#pragma bss_seg()
