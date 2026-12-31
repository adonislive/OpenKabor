/* 0x1006ea50 t3dGetDeviceResolution: the bit of T3DDeviceEntry.resolutions for the size and color depth in use, 0 for a width that isn't
   in the list. The height only counts at the widths 1280 and 1600, which have two: any other than 1024 or 1200 is taken for 720 or 900.
   Any color depth but 16 is taken for 32. Neither the DLL nor eqgame calls it. */
// COMPILE_FLAGS: /O2
#include "T3ddevi.h"

extern "C" unsigned int t3dGetDeviceResolution(void)
{
    switch (_t3dgGlobals.device.width) {
    case 640:
        return _t3dgGlobals.device.depth == 16 ? 0x1 : 0x10000;
    case 800:
        return _t3dgGlobals.device.depth == 16 ? 0x2 : 0x20000;
    case 1024:
        return _t3dgGlobals.device.depth == 16 ? 0x4 : 0x40000;
    case 1152:
        return _t3dgGlobals.device.depth == 16 ? 0x20 : 0x200000;
    case 1280:
        if (_t3dgGlobals.device.depth == 16)
            return _t3dgGlobals.device.height == 1024 ? 0x8 : 0x100;
        return _t3dgGlobals.device.height == 1024 ? 0x80000 : 0x1000000;
    case 1600:
        if (_t3dgGlobals.device.depth == 16)
            return _t3dgGlobals.device.height == 1200 ? 0x10 : 0x200;
        return _t3dgGlobals.device.height == 1200 ? 0x100000 : 0x2000000;
    case 1920:
        return _t3dgGlobals.device.depth == 16 ? 0x40 : 0x400000;
    case 2048:
        return _t3dgGlobals.device.depth == 16 ? 0x80 : 0x800000;
    }
    return 0;
}
