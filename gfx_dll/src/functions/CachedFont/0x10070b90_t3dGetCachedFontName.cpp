/* 0x10070b90 t3dGetCachedFontName: puts the name of the font into `name`: that of the font Windows really took. Without a font manager or
   the font, `name` stays as it is. */
// COMPILE_FLAGS: /O2
#include "FontManager.h"

extern "C" void t3dGetCachedFontName(EFontStyles style, CXStr& name)
{
    if (g_pFontManager) {   /* 0x10646550 */
        CCachedFont* font = g_pFontManager->GetCachedFont(style);   /* 0x10646550 */
        if (font)
            name = font->GetName();
    }
}
