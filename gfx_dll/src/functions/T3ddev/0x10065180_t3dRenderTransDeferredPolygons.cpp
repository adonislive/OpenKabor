/* 0x10065180 t3dRenderTransDeferredPolygons: draws the waiting polygons whose textures have holes, texture by texture: only the points whose
   alpha is above a limit are drawn. For a texture with flag 0x80 (of a world file with "_chr" or "equip" in its name) that is 0x10, for the
   others what stands in g_iRTDTLAlphaRef: 0xB0 at first, 0xC0 once a texture with the flag was drawn here. None waits afterwards.
   The DLL's own mistake: _t3dRenderBuffer 0x1006d820 leaves the limit of its last texture there. If that one had the flag, the textures
   without it are drawn with 0x10 the next time, until one with the flag comes. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"

extern "C" void t3dRenderTransDeferredPolygons(void)
{
    T3D_tagBMINFO* texture;

    switch (_t3dgGlobals.device.type) {
    case T3D_DEVICE_D3D:
        _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
        for (texture = _t3dgGlobals.device.usedTextures; texture; texture = texture->nextUsed) {
            if (texture->transPolygons) {
                t3dSelectTexture(texture);
                if (texture->flags & 0x80) {
                    g_iRTDTLAlphaRef = 0x10;
                    t3dRenderTransDeferredTriangleList(texture->transPolygons);
                    g_iRTDTLAlphaRef = 0xC0;
                } else {
                    t3dRenderTransDeferredTriangleList(texture->transPolygons);
                }
                texture->transPolygons = NULL;
            }
        }
        _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE);
        _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ZERO);
        _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
        _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_ZWRITEENABLE, TRUE);
        _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_ALWAYS);
        _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);
        if (_t3dgGlobals.device.bFogEnabled && d3d_fog_enabled_mode != TRUE) {
            _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_FOGENABLE, TRUE);
            d3d_fog_enabled_mode = TRUE;
        }
        _t3dgGlobals.device.chromaTriangles += _t3dgGlobals.device.trianglesDrawn;
        _t3dgGlobals.device.trianglesDrawn = 0;
        break;
    }
}
