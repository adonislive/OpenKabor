/* 0x1006c390 t3dClearRenderToBlack: makes the part of the screen a camera draws to black, or without a camera the whole screen, and clears the
   depths there. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"

extern "C" void t3dClearRenderToBlack(T3D_CAMERA* camera)
{
    D3DVIEWPORT8 old;
    D3DRECT rect;

    switch (_t3dgGlobals.device.type) {
    case T3D_DEVICE_D3D:
        if (!camera) {
            clear_back_buffer(&old);
        } else {
            rect.x1 = (int)camera->renderWindowLeft;
            rect.y1 = (int)camera->renderWindowTop;
            rect.x2 = rect.x1 + camera->renderBufferWidth;
            rect.y2 = rect.y1 + camera->renderBufferHeight;
            if (_t3dgGlobals.device.pD3DDevice8->Clear(1, &rect, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER, 0xFF000000, 1.0f, 0))
                _t3dgGlobals.device.pD3DDevice8->Clear(1, &rect, D3DCLEAR_TARGET, 0xFF000000, 1.0f, 0);
        }
        break;
    }
}
