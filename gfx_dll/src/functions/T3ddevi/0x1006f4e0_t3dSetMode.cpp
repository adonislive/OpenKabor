/* 0x1006f4e0 t3dSetMode: sets the screen to this size in pixels, refresh rate (0 for the card's own) and color depth (16 or 32), when one
   of them isn't in use already. A window is kept only when the color depth is _t3dgGlobals.device.desktopDepth. Whether the card has the
   mode isn't asked. Gives always 0, also when t3dSwitchD3DVideoMode 0x1006ebe0 fails: the DLL's own mistake
   (t3dSwitchMode 0x1006eb90 tests that). */
// COMPILE_FLAGS: /O2
#include "T3ddevi.h"

extern "C" int t3dSetMode(unsigned int width, unsigned int height, unsigned int refresh, int depth)
{
    if (_t3dgGlobals.device.width != width || _t3dgGlobals.device.height != height || _t3dgGlobals.device.refresh != refresh ||
        _t3dgGlobals.device.depth != depth) {
        if (_t3dgGlobals.device.type == T3D_DEVICE_D3D) {
            _t3dgGlobals.device.width = width;
            _t3dgGlobals.device.height = height;
            _t3dgGlobals.device.refresh = refresh;
            _t3dgGlobals.device.depth = depth;
            _t3dgGlobals.device.bFullScreen = _t3dgGlobals.device.bWantFullScreen;
            if (_t3dgGlobals.device.desktopDepth == depth) {
                _t3dgGlobals.device.bCanRenderWindowed = 1;
            } else {
                _t3dgGlobals.device.bCanRenderWindowed = 0;
                _t3dgGlobals.device.bFullScreen = 1;
            }
            t3dSwitchD3DVideoMode();
        }
    }
    return 0;
}
