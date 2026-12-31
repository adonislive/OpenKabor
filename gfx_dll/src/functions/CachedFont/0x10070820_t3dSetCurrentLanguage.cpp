/* 0x10070820 t3dSetCurrentLanguage: sets the language, 0 to 7, that decides which fonts the styles stand for: 1 Korean, 3 Japanese,
   6 Chinese, all others Arial (CFontManager::InitializeFontArrays 0x10073c30). The DLL's own mistake: nothing checks the
   number; the table has no styles for another one, and CFontManager::GetCachedFont 0x10073a10 crashes (from 8 to 31 on a NULL pointer). */
// COMPILE_FLAGS: /O2
#include "FontManager.h"

extern "C" void t3dSetCurrentLanguage(int language)
{
    if (g_pFontManager)   /* 0x10646550 */
        g_pFontManager->language = (ESupportedLanguages)language;   /* 0x10646550 */
}
