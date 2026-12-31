/* 0x10070e70 _t3dRestoreCachedFonts: after the device was reset: makes the fonts' vertex and index buffer again. Whether that worked is not
   looked at. */
// COMPILE_FLAGS: /O2
#include "FontManager.h"

void _t3dRestoreCachedFonts(void)
{
    if (g_pFontManager) {   /* 0x10646550 */
        g_pFontManager->CreateVertexBuffer();   /* 0x10646550 */
        g_pFontManager->SetDiscard(true);   /* 0x10646550 */
    }
}
