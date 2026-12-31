/* 0x1006e750 t3dChangeDeviceResolution: sets the screen to the size and color depth of resolution, one bit of T3DDeviceEntry.resolutions.
   A window is kept only when the color depth is _t3dgGlobals.device.desktopDepth. Nothing happens when the size and color depth are in use
   already. Gives 0, or -49858 when the card doesn't have the size. The DLL's own mistakes: with more bits than one a size and color depth
   are used that were never set, and 0 comes back also when t3dSwitchD3DVideoMode 0x1006ebe0 fails (t3dSwitchMode 0x1006eb90 tests that). */
// COMPILE_FLAGS: /O2
#include "T3ddevi.h"

extern "C" int t3dChangeDeviceResolution(unsigned int resolution)
{
    int result = 0;
    unsigned int width, height;
    int depth;

    if (resolution & _t3dgGlobals.device.resolutions) {
        switch (resolution) {
        case 0x1:
            width = 640;
            height = 480;
            depth = 16;
            break;
        case 0x2:
            width = 800;
            height = 600;
            depth = 16;
            break;
        case 0x4:
            width = 1024;
            height = 768;
            depth = 16;
            break;
        case 0x8:
            width = 1280;
            height = 1024;
            depth = 16;
            break;
        case 0x10:
            width = 1600;
            height = 1200;
            depth = 16;
            break;
        case 0x20:
            width = 1152;
            height = 864;
            depth = 16;
            break;
        case 0x40:
            width = 1920;
            height = 1440;
            depth = 16;
            break;
        case 0x80:
            width = 2048;
            height = 1536;
            depth = 16;
            break;
        case 0x100:
            width = 1280;
            height = 720;
            depth = 16;
            break;
        case 0x200:
            width = 1600;
            height = 900;
            depth = 16;
            break;
        case 0x10000:
            width = 640;
            height = 480;
            depth = 32;
            break;
        case 0x20000:
            width = 800;
            height = 600;
            depth = 32;
            break;
        case 0x40000:
            width = 1024;
            height = 768;
            depth = 32;
            break;
        case 0x80000:
            width = 1280;
            height = 1024;
            depth = 32;
            break;
        case 0x100000:
            width = 1600;
            height = 1200;
            depth = 32;
            break;
        case 0x200000:
            width = 1152;
            height = 864;
            depth = 32;
            break;
        case 0x400000:
            width = 1920;
            height = 1440;
            depth = 32;
            break;
        case 0x800000:
            width = 2048;
            height = 1536;
            depth = 32;
            break;
        case 0x1000000:
            width = 1280;
            height = 720;
            depth = 32;
            break;
        case 0x2000000:
            width = 1600;
            height = 900;
            depth = 32;
            break;
        }
        if (_t3dgGlobals.device.width != width || _t3dgGlobals.device.height != height || _t3dgGlobals.device.depth != depth) {
            switch (_t3dgGlobals.device.type) {
            case T3D_DEVICE_D3D:
                _t3dgGlobals.device.width = width;
                _t3dgGlobals.device.height = height;
                _t3dgGlobals.device.depth = depth;
                _t3dgGlobals.device.bFullScreen = _t3dgGlobals.device.bWantFullScreen;
                if (_t3dgGlobals.device.desktopDepth == depth) {
                    _t3dgGlobals.device.bCanRenderWindowed = 1;
                } else {
                    _t3dgGlobals.device.bCanRenderWindowed = 0;
                    _t3dgGlobals.device.bFullScreen = 1;
                }
                t3dSwitchD3DVideoMode();
                break;
            }
        }
    } else {
        stfdebug("t3dChangeDeviceResolution: Device does not support resolution.\n");
        result = -49858;
    }
    return result;
}
