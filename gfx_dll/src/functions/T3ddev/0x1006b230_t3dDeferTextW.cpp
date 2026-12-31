/* 0x1006b230 t3dDeferTextW: keeps a copy of a text to be drawn in front of the 3D view of this frame, at point's x and y on the screen, with a
   font drawn from a texture. flags are CD3DFont::DrawText's (D3DFONT_FILTERED, 4). An empty text is left out, and so is one when 800 are
   waiting already. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"

extern "C" void t3dDeferTextW(const wchar_t* text, T3D_FONT* font, T3D_XYZ* point, D3DCOLOR color, DWORD flags)
{
    int length;

    if (s_iNumDeferredText < 800) {
        length = wcslen(text);
        if (length > 0) {
            s_aDeferredText[s_iNumDeferredText].overlay = NULL;
            s_aDeferredText[s_iNumDeferredText].next = NULL;
            s_aDeferredText[s_iNumDeferredText].font = font;
            s_aDeferredText[s_iNumDeferredText].point = *point;
            s_aDeferredText[s_iNumDeferredText].color = color;
            s_aDeferredText[s_iNumDeferredText].flags = flags;
            s_aDeferredText[s_iNumDeferredText].length = wcslen(text);
            s_aDeferredText[s_iNumDeferredText].text = (wchar_t*)t3dAllocateMemory((length + 2) * sizeof(wchar_t));
            wcscpy(s_aDeferredText[s_iNumDeferredText].text, text);
            s_aDeferredText[s_iNumDeferredText].text[length] = 0;
            add_deferred_2d_item(3, s_iNumDeferredText);
            s_iNumDeferredText++;
        }
    }
}
