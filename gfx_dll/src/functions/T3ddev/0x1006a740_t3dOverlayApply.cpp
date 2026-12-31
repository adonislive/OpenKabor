/* 0x1006a740 t3dOverlayApply: has a part of an overlay drawn in front of the 3D view of this frame, with its upper left corner at x, y on the
   screen. Nothing happens when 1000 are waiting already or the overlay has no texture. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"

extern "C" void t3dOverlayApply(T3D_OVERLAY* overlay, int x, int y, RECT* part)
{
    if (overlay->texture || overlay->textures) {
        if (g_iNumDeferredOverlays < 1000) {
            g_aDeferredOverlay[g_iNumDeferredOverlays].x = x;
            g_aDeferredOverlay[g_iNumDeferredOverlays].y = y;
            g_aDeferredOverlay[g_iNumDeferredOverlays].width = (float)overlay->width;
            g_aDeferredOverlay[g_iNumDeferredOverlays].height = (float)overlay->height;
            g_aDeferredOverlay[g_iNumDeferredOverlays].part = *part;
            g_aDeferredOverlay[g_iNumDeferredOverlays].texture = overlay->texture;
            g_aDeferredOverlay[g_iNumDeferredOverlays].textures = overlay->textures;
            if (overlay->flags & 1)
                g_aDeferredOverlay[g_iNumDeferredOverlays].field_28 = 1;
            else
                g_aDeferredOverlay[g_iNumDeferredOverlays].field_28 = 0;
            add_deferred_2d_item(2, g_iNumDeferredOverlays);
            g_iNumDeferredOverlays++;
        }
    }
}
