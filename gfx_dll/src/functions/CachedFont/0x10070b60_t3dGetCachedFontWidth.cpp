/* 0x10070b60 t3dGetCachedFontWidth: gives the width of one character in pixels, 0 without a font manager or the font. Its -1 for a
   character that can't be made never comes (CCachedFont::GetWidth 0x10076500). */
// COMPILE_FLAGS: /O2
#include "FontManager.h"

extern "C" int t3dGetCachedFontWidth(EFontStyles style, wchar_t character)
{
    int result = 0;

    if (g_pFontManager) {   /* 0x10646550 */
        CCachedFont* font = g_pFontManager->GetCachedFont(style);   /* 0x10646550 */
        if (font)
            result = font->GetWidth(character);
    }
    return result;
}
