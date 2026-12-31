/* 0x10070a00 t3dDeferCachedNameTagTextW: notes a name tag down, to be drawn when the frame is finished (_t3dRenderDeferred2DItems
   0x1006b7f0). When 200 are waiting already it is left out. Always 0.
   style: the font, 0 to 6; place: the rectangle in pixels that the text is scaled to; color: 0xAARRGGBB; depth: for the depth buffer, so
   that what stands in front of it hides it. */
// COMPILE_FLAGS: /O2
#include "FontManager.h"

extern "C" int t3dDeferCachedNameTagTextW(EFontStyles style, CXStr text, CXRect place, unsigned long color, float depth)
{
    if (text.GetLength() > 0 && s_iNumDeferredCachedNameTagText < 200) {   /* 0x1064654c */
        CXStr copy((wchar_t*)text);
        s_aDeferredCachedNameTagText[s_iNumDeferredCachedNameTagText].style = style;   /* 0x10644c48, 0x1064654c */
        s_aDeferredCachedNameTagText[s_iNumDeferredCachedNameTagText].text = copy;   /* 0x10644c48, 0x1064654c */
        s_aDeferredCachedNameTagText[s_iNumDeferredCachedNameTagText].place = place;   /* 0x10644c48, 0x1064654c */
        s_aDeferredCachedNameTagText[s_iNumDeferredCachedNameTagText].color = color;   /* 0x10644c48, 0x1064654c */
        s_aDeferredCachedNameTagText[s_iNumDeferredCachedNameTagText].depth = depth;   /* 0x10644c48, 0x1064654c */
        t3dAddDeferred2DItem(5, s_iNumDeferredCachedNameTagText);   /* 5: a name tag; 0x1064654c */
        s_iNumDeferredCachedNameTagText++;   /* 0x1064654c */
    }
    return 0;
}
