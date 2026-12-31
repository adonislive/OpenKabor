/* 0x10070af0 t3dGetCachedTextExtentW: gives the width of the text's widest line in pixels; only a line break ends a line. 0 without a font
   manager or the font. */
// COMPILE_FLAGS: /O2
#include "FontManager.h"

extern "C" int t3dGetCachedTextExtentW(EFontStyles style, CXStr text)
{
    int result = 0;

    if (g_pFontManager) {   /* 0x10646550 */
        CCachedFont* font = g_pFontManager->GetCachedFont(style);   /* 0x10646550 */
        if (font)
            result = font->GetTextExtent(text);
    }
    return result;
}
