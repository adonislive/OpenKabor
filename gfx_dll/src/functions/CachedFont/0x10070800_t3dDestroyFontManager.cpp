/* 0x10070800 t3dDestroyFontManager: frees the font manager with its fonts, if there is one. */
// COMPILE_FLAGS: /O2
#include "FontManager.h"

extern "C" void t3dDestroyFontManager(void)
{
    if (g_pFontManager) {   /* 0x10646550 */
        delete g_pFontManager;   /* 0x10646550 */
        g_pFontManager = 0;   /* 0x10646550 */
    }
}
