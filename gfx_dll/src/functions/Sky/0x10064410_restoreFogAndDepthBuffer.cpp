/* 0x10064410 restoreFogAndDepthBuffer (our name; restoreSpecialEffectsState here before): after the sky: the fog as it was before
   (bPreSkyFogEnabled), the depth buffer on. */
// COMPILE_FLAGS: /O2
#include "Sky.h"

extern "C" void restoreFogAndDepthBuffer(void)
{
    _t3dgGlobals.device.bFogEnabled = bPreSkyFogEnabled;
    switch (_t3dgGlobals.device.type) {
    case T3D_DEVICE_D3D:
        if (_t3dgGlobals.device.pD3DDevice8) {
            _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_ZENABLE, TRUE);
            _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_ZWRITEENABLE, TRUE);
        }
        t3dD3DEnableFog(_t3dgGlobals.device.bFogEnabled);
        break;
    }
}
