/* 0x1006a520 t3dOverlayCreate: makes an overlay with a texture of its own, 16 bits a point, one of them for transparent. flags: those of
   T3D_OVERLAY (T3ddev.h). Gives it, or NULL when the texture could not be made. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"
#include "d3dx8.h"

extern "C" T3D_OVERLAY* t3dOverlayCreate(int width, int height, int flags)
{
    T3D_OVERLAY* overlay;

    overlay = (T3D_OVERLAY*)t3dAllocateMemory(sizeof(T3D_OVERLAY));
    if (overlay) {
        overlay->width = width;
        overlay->height = height;
        overlay->flags = flags;
        overlay->source = NULL;
        if (D3DXCreateTexture(_t3dgGlobals.device.pD3DDevice8, overlay->width, overlay->height, 1, 0, D3DFMT_A1R5G5B5, D3DPOOL_MANAGED, &overlay->texture)) {
            t3dFreeMemory(overlay);
            overlay = NULL;
        }
    }
    return overlay;
}
