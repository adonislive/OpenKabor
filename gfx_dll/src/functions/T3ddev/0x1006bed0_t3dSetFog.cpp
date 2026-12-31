/* 0x1006bed0 t3dSetFog: switches the fog on or off and sets how far from the camera it starts, where it hides everything, and its color.
   Gives 0. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"

extern "C" int t3dSetFog(int bEnable, float start, float end, unsigned char r, unsigned char g, unsigned char b)
{
    float fogStart, fogEnd;

    _t3dgGlobals.device.bFogEnabled = bEnable;
    _t3dgGlobals.device.fogColor = (r << 16) | (g << 8) | b;
    _t3dgGlobals.device.fogStartDistance = start;
    _t3dgGlobals.device.fogEndDistance = end;
    if (_t3dgGlobals.device.bFogEnabled) {
        if (_t3dgGlobals.device.depth == 16) {
            if (_t3dgGlobals.device.b565)
                _t3dgGlobals.device.deviceFogColor = T3D_565(r, g, b);
            else
                _t3dgGlobals.device.deviceFogColor = T3D_1555(r, g, b);
        } else {
            _t3dgGlobals.device.deviceFogColor = (r << 16) | (g << 8) | b;
        }
        _t3dgGlobals.device.fogStart = start;
        _t3dgGlobals.device.fogScale = 255.0f / (end - start);
        enable_fog(1);
        _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_FOGCOLOR, _t3dgGlobals.device.fogColor);
        fogStart = _t3dgGlobals.device.fogStart;
        fogEnd = _t3dgGlobals.device.fogEndDistance;
        if (_t3dgGlobals.device.caps.RasterCaps & D3DPRASTERCAPS_FOGTABLE) {
            _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_FOGVERTEXMODE, D3DFOG_NONE);
            _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_FOGTABLEMODE, D3DFOG_LINEAR);
        } else {
            _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_FOGVERTEXMODE, D3DFOG_LINEAR);
            _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_FOGTABLEMODE, D3DFOG_NONE);
        }
        _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_FOGSTART, *(DWORD*)&fogStart);
        _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_FOGEND, *(DWORD*)&fogEnd);
    } else {
        enable_fog(0);
    }
    return 0;
}
