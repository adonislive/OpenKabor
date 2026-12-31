/* 0x1006c4b0 t3dClearBackBuffer: makes the whole picture that is being drawn black and clears its depths. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"

extern "C" void t3dClearBackBuffer(void)
{
    D3DVIEWPORT8 old;

    switch (_t3dgGlobals.device.type) {
    case T3D_DEVICE_D3D:
        clear_back_buffer(&old);
        break;
    }
}
