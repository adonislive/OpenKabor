/* 0x10070d80 _t3dRenderDeferredCachedNameTagText: draws name tag number `index` of those that t3dDeferCachedNameTagTextW 0x10070a00 noted
   down, centered (flag 16). */
// COMPILE_FLAGS: /O2
#include "FontManager.h"

void _t3dRenderDeferredCachedNameTagText(int index)
{
    if (index >= 0 && index < 200 && s_aDeferredCachedNameTagText[index].text.GetLength()) {   /* 0x10644c48 */
        if (g_pFontManager) {   /* 0x10646550 */
            CCachedFont* font = g_pFontManager->GetCachedFont(s_aDeferredCachedNameTagText[index].style);   /* 0x10644c48, 0x10646550 */
            if (font)
                font->DrawNameTagText(s_aDeferredCachedNameTagText[index].text, s_aDeferredCachedNameTagText[index].place,   /* 0x10644c48 */
                                      s_aDeferredCachedNameTagText[index].color, 16,   /* 0x10644c48 */
                                      s_aDeferredCachedNameTagText[index].depth);   /* 0x10644c48 */
        }
    }
}
