/* 0x1006aca0 t3dOverlayLock: opens an overlay's texture for writing: bits gets its points, pitch the bytes from one line to the next. An overlay
   of six textures is not opened, and nothing is set. t3dOverlayUnlock 0x1006ace0 ends it. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"

extern "C" void t3dOverlayLock(T3D_OVERLAY* overlay, void** bits, int* pitch)
{
    D3DLOCKED_RECT locked;

    if (overlay->texture) {
        overlay->texture->LockRect(0, &locked, NULL, 0);
        *bits = locked.pBits;
        *pitch = locked.Pitch;
    }
}
