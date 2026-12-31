/* 0x10070c30 t3dCachedFontFillIndexArray: finds where each line of a text starts when it is wrapped at `width` pixels, puts that into `starts`
   and gives the number of lines (CCachedFont::FillIndexArray 0x100786d0, which tells what begin and end are). 0 without a font
   manager or the font. */
// COMPILE_FLAGS: /O2
#include "FontManager.h"

extern "C" int t3dCachedFontFillIndexArray(EFontStyles style, CXStr text, int width, ArrayClass2<int>& starts, int begin, int* end)
{
    int result = 0;

    if (g_pFontManager) {   /* 0x10646550 */
        CCachedFont* font = g_pFontManager->GetCachedFont(style);   /* 0x10646550 */
        if (font)
            result = font->FillIndexArray(text, width, starts, begin, end);
    }
    return result;
}
