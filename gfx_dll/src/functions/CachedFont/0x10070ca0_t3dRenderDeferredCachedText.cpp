/* 0x10070ca0 _t3dRenderDeferredCachedText: draws text number `index` of those that t3dDeferCachedTextW 0x10070840 noted down. */
// COMPILE_FLAGS: /O2
#include "FontManager.h"

void _t3dRenderDeferredCachedText(int index)
{
    if (index >= 0 && index < 1000 && s_aDeferredCachedText[index].text.GetLength()) {   /* 0x10638128 */
        if (g_pFontManager) {   /* 0x10646550 */
            CCachedFont* font = g_pFontManager->GetCachedFont(s_aDeferredCachedText[index].style);   /* 0x10638128, 0x10646550 */
            if (font)
                font->DrawWrappedText(s_aDeferredCachedText[index].text, s_aDeferredCachedText[index].place,   /* 0x10638128 */
                                      s_aDeferredCachedText[index].clip, s_aDeferredCachedText[index].color,   /* 0x10638128 */
                                      s_aDeferredCachedText[index].flags, s_aDeferredCachedText[index].start);   /* 0x10638128 */
        }
    }
}
