/* 0x1006a640 t3dOverlayDestroy: frees an overlay and its pictures or the texture it was opened with; with flag 2 those belong to somebody else
   and stay. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"

extern "C" void t3dOverlayDestroy(void* world, T3D_OVERLAY* overlay)
{
    if (overlay) {
        if (!(overlay->flags & 2)) {
            if (overlay->source) {
                t3dUndefineBMInfo(world, &overlay->source);
            } else {
                if (overlay->texture)
                    overlay->texture->Release();
                if (overlay->textures) {
                    if (overlay->textures[5])
                        overlay->textures[5]->Release();
                    if (overlay->textures[4])
                        overlay->textures[4]->Release();
                    if (overlay->textures[3])
                        overlay->textures[3]->Release();
                    if (overlay->textures[2])
                        overlay->textures[2]->Release();
                    if (overlay->textures[1])
                        overlay->textures[1]->Release();
                    if (overlay->textures[0])
                        overlay->textures[0]->Release();
                    overlay->textures[5] = NULL;
                    overlay->textures[4] = NULL;
                    overlay->textures[3] = NULL;
                    overlay->textures[2] = NULL;
                    overlay->textures[1] = NULL;
                    overlay->textures[0] = NULL;
                    t3dFreeMemory(overlay->textures);
                }
            }
            memset(overlay, 0, sizeof(T3D_OVERLAY));
        }
        t3dFreeMemory(overlay);
    }
}
