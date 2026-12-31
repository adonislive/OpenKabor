/* 0x10064c60 t3dInitDevRFrameLinks: the device's lists of what is drawn in a frame, and of the textures used in it, start empty. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"

extern "C" void t3dInitDevRFrameLinks(void)
{
    _t3dgGlobals.device.polygons = NULL;
    _t3dgGlobals.device.translPolygons = NULL;
    _t3dgGlobals.device.field_300 = NULL;
    _t3dgGlobals.device.usedTextures = NULL;
}
