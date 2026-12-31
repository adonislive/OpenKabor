/* 0x10070840 t3dDeferCachedTextW: notes a text down, to be drawn in front of the 3D view when the frame is finished
   (_t3dRenderDeferred2DItems 0x1006b7f0), and gives 0. When 1000 texts are waiting already it is left out.
   With flag 2 it notes nothing and draws nothing: it gives how many lines the text would have.
   style: the font, 0 to 6; place: the rectangle the text is wrapped in, in pixels; clip: only what is inside is drawn; color: 0xAARRGGBB;
   flags and start: see CCachedFont::DrawWrappedText 0x10076fa0.
   The DLL's own mistake: with flag 2 and without a font manager it crashes; the other functions here check for one. */
// COMPILE_FLAGS: /O2
#include "FontManager.h"

extern "C" int t3dDeferCachedTextW(EFontStyles style, CXStr text, CXRect place, CXRect clip, unsigned long color,
                                   unsigned short flags, int start)
{
    int result = 0;

    if (text.GetLength() > 0) {
        if (flags & 2) {
            CCachedFont* font = g_pFontManager->GetCachedFont(style);   /* 0x10646550 */
            if (font)
                result = font->DrawWrappedText(text, place, clip, color, flags, start);
        } else if (s_iNumDeferredCachedText < 1000) {   /* 0x10646548 */
            CXStr copy((wchar_t*)text);
            s_aDeferredCachedText[s_iNumDeferredCachedText].style = style;   /* 0x10638128, 0x10646548 */
            s_aDeferredCachedText[s_iNumDeferredCachedText].text = copy;   /* 0x10638128, 0x10646548 */
            s_aDeferredCachedText[s_iNumDeferredCachedText].place = place;   /* 0x10638128, 0x10646548 */
            s_aDeferredCachedText[s_iNumDeferredCachedText].clip = clip;   /* 0x10638128, 0x10646548 */
            s_aDeferredCachedText[s_iNumDeferredCachedText].color = color;   /* 0x10638128, 0x10646548 */
            s_aDeferredCachedText[s_iNumDeferredCachedText].flags = flags;   /* 0x10638128, 0x10646548 */
            s_aDeferredCachedText[s_iNumDeferredCachedText].start = start;   /* 0x10638128, 0x10646548 */
            t3dAddDeferred2DItem(4, s_iNumDeferredCachedText);   /* 4: a text of this kind; 0x10646548 */
            s_iNumDeferredCachedText++;   /* 0x10646548 */
        }
    }
    return result;
}
