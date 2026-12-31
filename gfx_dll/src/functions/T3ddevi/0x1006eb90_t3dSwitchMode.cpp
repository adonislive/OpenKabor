/* 0x1006eb90 t3dSwitchMode: changes from the full screen to a window, when the card can do that, and back. bWantFullScreen stays, so the
   next t3dSetMode 0x1006f4e0 that changes something goes back to what t3dInitializeDevice 0x1006dd80 was asked for. Gives 0, or -49858
   when t3dSwitchD3DVideoMode 0x1006ebe0 fails. Neither the DLL nor eqgame calls it. */
// COMPILE_FLAGS: /O2
#include "T3ddevi.h"

extern "C" int t3dSwitchMode(void)
{
    switch (_t3dgGlobals.device.type) {
    case T3D_DEVICE_D3D:
        if (_t3dgGlobals.device.bFullScreen) {
            if (_t3dgGlobals.device.bCanRenderWindowed)
                _t3dgGlobals.device.bFullScreen = 0;
        } else {
            _t3dgGlobals.device.bFullScreen = 1;
        }
        if (t3dSwitchD3DVideoMode() < 0)
            return -49858;
    }
    return 0;
}
