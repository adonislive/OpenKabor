/* 0x10070be0 t3dGetCachedFontHeight: gives the height of a line of the font in pixels, 0 without a font manager or the font. */
// COMPILE_FLAGS: /O2
#include "FontManager.h"

extern "C" int t3dGetCachedFontHeight(EFontStyles style)
{
    int result = 0;

    if (g_pFontManager) {   /* 0x10646550 */
        CCachedFont* font = g_pFontManager->GetCachedFont(style);   /* 0x10646550 */
        if (font)
            result = font->charHeight;
    }
    return result;
}
