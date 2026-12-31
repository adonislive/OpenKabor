/* 0x1006e580 t3dReinitializeDevice: makes the device ready for the next zone; eqgame calls it when it has taken the world down. Empties
   the device's list of textures, sets the picture to the whole size and the card to its first state (t3dD3DSetDefaultRenderState
   0x1006f010), and takes the zone's textures off the total count and size. As long as every texture that isn't the interface's is the
   zone's, they stay in the total instead, and from then on t3dDoFPSOverlay 0x10069b70 shows them as global ones. Gives 0, or -1 when no
   device was ever made. After t3dReleaseDevice 0x1006e640 it doesn't notice that the device is gone and would crash. */
// COMPILE_FLAGS: /O2
#include "T3ddevi.h"

extern "C" int t3dReinitializeDevice(void)
{
    switch (_t3dgGlobals.device.type) {
    case T3D_DEVICE_D3D:
        t3dClearDevTextureCache(&_t3dgGlobals.device);
        memset(&_t3dgGlobals.device.viewport, 0, sizeof(_t3dgGlobals.device.viewport));
        _t3dgGlobals.device.viewport.X = 0;
        _t3dgGlobals.device.viewport.Y = 0;
        _t3dgGlobals.device.viewport.Width = _t3dgGlobals.device.width;
        _t3dgGlobals.device.viewport.Height = _t3dgGlobals.device.height;
        _t3dgGlobals.device.viewport.MinZ = 0.0f;
        _t3dgGlobals.device.viewport.MaxZ = 1.0f;
        _t3dgGlobals.device.pD3DDevice8->SetViewport(&_t3dgGlobals.device.viewport);
        t3dD3DSetDefaultRenderState();
        if (g_iMemoryUsedForGlobalTextures - g_iMemoryUsedForUITextures != g_iMemoryUsedForZoneTextures) {
            g_iMemoryUsedForGlobalTextures -= g_iMemoryUsedForZoneTextures;
            g_iNumberOfTexturesGlobal -= g_iNumberOfTexturesZone;
        }
        g_iMemoryUsedForZoneTextures = 0;
        g_iNumberOfTexturesZone = 0;
        return 0;
    }
    return -1;
}
