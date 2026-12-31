/* 0x10070c10 t3dGetCachedFontKerning: always 0: these fonts move no letters closer together. It only looks the font up, which makes it if
   it was not there. eqgame also hands over two characters, which nothing here looks at. */
// COMPILE_FLAGS: /O2
#include "FontManager.h"

extern "C" int t3dGetCachedFontKerning(EFontStyles style)
{
    if (g_pFontManager)   /* 0x10646550 */
        g_pFontManager->GetCachedFont(style);   /* 0x10646550 */
    return 0;
}
