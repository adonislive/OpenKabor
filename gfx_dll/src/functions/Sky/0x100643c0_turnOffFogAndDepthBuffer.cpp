/* 0x100643c0 turnOffFogAndDepthBuffer (our name; disableSpecialEffects here before): turns off fog and the depth buffer (its test and
   writing to it) for the sky, which is behind everything. */
// COMPILE_FLAGS: /O2
#include "Sky.h"

extern "C" void turnOffFogAndDepthBuffer(void)
{
    _t3dgGlobals.device.bFogEnabled = 0;
    switch (_t3dgGlobals.device.type) {
    case T3D_DEVICE_D3D:
        if (_t3dgGlobals.device.pD3DDevice8) {
            _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_ZENABLE, FALSE);
            _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_ZWRITEENABLE, FALSE);
        }
        t3dD3DEnableFog(FALSE);
        break;
    }
}
