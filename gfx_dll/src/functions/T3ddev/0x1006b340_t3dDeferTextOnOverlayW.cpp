/* 0x1006b340 t3dDeferTextOnOverlayW: keeps a copy of a text that _t3dPrepareDeferredText 0x1006b4a0 will write on an overlay, at point's x and y
   on it, with a font of Windows. flags are those of SetTextAlign (TA_RIGHT and the like). Those of one overlay stay together in the list.
   The color is kept but not used. Nothing is kept when 800 are waiting already. The DLL's own mistake: nothing frees the copy. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"

extern "C" void t3dDeferTextOnOverlayW(const wchar_t* text, T3D_FONT* font, T3D_XYZ* point, D3DCOLOR color, DWORD flags, T3D_OVERLAY* overlay)
{
    T3DDeferredText* previous = NULL;
    T3DDeferredText* current = s_firstDeferredOverlay;

    if (s_iNumDeferredOverlays < 800) {
        s_aDeferredOverlays[s_iNumDeferredOverlays].overlay = overlay;
        s_aDeferredOverlays[s_iNumDeferredOverlays].font = font;
        s_aDeferredOverlays[s_iNumDeferredOverlays].point = *point;
        s_aDeferredOverlays[s_iNumDeferredOverlays].color = color;
        s_aDeferredOverlays[s_iNumDeferredOverlays].flags = flags;
        s_aDeferredOverlays[s_iNumDeferredOverlays].length = wcslen(text);
        s_aDeferredOverlays[s_iNumDeferredOverlays].text =
            (wchar_t*)t3dAllocateMemory((s_aDeferredOverlays[s_iNumDeferredOverlays].length + 2) * sizeof(wchar_t));
        wcscpy(s_aDeferredOverlays[s_iNumDeferredOverlays].text, text);
        s_aDeferredOverlays[s_iNumDeferredOverlays].text[s_aDeferredOverlays[s_iNumDeferredOverlays].length] = 0;
        while (current) {
            if (current->overlay == overlay) {
                s_aDeferredOverlays[s_iNumDeferredOverlays].next = current;
                if (previous)
                    previous->next = &s_aDeferredOverlays[s_iNumDeferredOverlays];
                break;
            }
            previous = current;
            current = current->next;
        }
        if (!current) {
            s_aDeferredOverlays[s_iNumDeferredOverlays].next = s_firstDeferredOverlay;
            s_firstDeferredOverlay = &s_aDeferredOverlays[s_iNumDeferredOverlays];
        }
        if (current == s_firstDeferredOverlay)
            s_firstDeferredOverlay = &s_aDeferredOverlays[s_iNumDeferredOverlays];
    }
    s_iNumDeferredOverlays++;
}
