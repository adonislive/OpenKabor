/* 0x10064c80 t3dClearDevRFrameLinks: the end of a frame: empties the device's lists of things to draw and those of each texture used in this
   frame; no texture counts as used any more. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"

extern "C" void t3dClearDevRFrameLinks(void)
{
    T3D_tagBMINFO* texture;

    _t3dgGlobals.device.polygons = NULL;
    _t3dgGlobals.device.translPolygons = NULL;
    _t3dgGlobals.device.field_300 = NULL;
    for (texture = _t3dgGlobals.device.usedTextures; texture; texture = texture->nextUsed) {
        texture->polygons = NULL;
        texture->transPolygons = NULL;
        texture->translPolygons = NULL;
        texture->bUsed = FALSE;
        texture->opaquePolys = NULL;
        texture->chromaPolys = NULL;
        texture->alphaPolys = NULL;
        texture->field_64 = NULL;
    }
    _t3dgGlobals.device.usedTextures = NULL;
}
