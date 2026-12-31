/* 0x1006ace0 t3dOverlayUnlock: ends what t3dOverlayLock 0x1006aca0 began. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"

extern "C" void t3dOverlayUnlock(T3D_OVERLAY* overlay)
{
    if (overlay->texture)
        overlay->texture->UnlockRect(0);
}
