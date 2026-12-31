/* 0x10070e60 _t3dInvalidateCachedFonts: before the device is reset: releases the fonts' vertex and index buffer, which a reset does not
   allow to be there. The fonts and their textures stay. */
// COMPILE_FLAGS: /O2
#include "FontManager.h"

void _t3dInvalidateCachedFonts(void)
{
    if (g_pFontManager)   /* 0x10646550 */
        g_pFontManager->ReleaseVertexBuffer();   /* 0x10646550 */
}
