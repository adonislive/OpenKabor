/* 0x1006c540 t3dClearDisplayBuffers: makes both pictures black, the one that is shown and the one that is being drawn: clears, shows it as
   t3dUpdateDisplay 0x1006bca0 does (with what waits for the front of the 3D view), and clears again. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"

extern "C" void t3dClearDisplayBuffers(void)
{
    D3DVIEWPORT8 old;

    switch (_t3dgGlobals.device.type) {
    case T3D_DEVICE_D3D:
        clear_back_buffer(&old);
        break;
    }
    update_display();
    switch (_t3dgGlobals.device.type) {
    case T3D_DEVICE_D3D:
        clear_back_buffer(&old);
        break;
    }
}
