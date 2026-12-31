/* 0x10064cd0 t3dSelectTexture: sets the texture for what is drawn next, or none (NULL), and the second texture that some have on top of them.
   How the two go together follows from the texture's detailType; g_bDoDetailNow, g_bTintSecondLayer and g_bDoSingleDetailNow tell
   t3dRenderDeferredTriangleList 0x100680b0. Counts the texture among those used in this frame. Gives 0. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"

extern "C" int t3dSelectTexture(T3D_tagBMINFO* texture)
{
    static int iLastType = -1;              /* what the second stage was left with: 1 nothing, 2 a finer texture mixed in, 3 a second texture that is
                                               only set, not switched on; -1 at the start */

    switch (_t3dgGlobals.device.type) {
    case T3D_DEVICE_D3D:
        g_bDoDetailNow = FALSE;
        g_bDoSingleDetailNow = FALSE;
        g_bTintSecondLayer = FALSE;
        if (texture) {
            mark_texture_as_used(texture);
            if (texture->detailType == 1 && texture->detail) {          /* finer textures by a map */
                _t3dgGlobals.device.pD3DDevice8->SetTexture(0, texture->texture);
                if (iLastType != 1) {
                    _t3dgGlobals.device.pD3DDevice8->SetTexture(1, NULL);
                    if (iLastType != 3)
                        _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);
                }
                g_bDoDetailNow = TRUE;
                iLastType = 1;
            } else if (texture->detailType == 2 && texture->detail) {   /* a second texture over it */
                _t3dgGlobals.device.pD3DDevice8->SetTexture(0, texture->texture);
                _t3dgGlobals.device.pD3DDevice8->SetTexture(1, texture->detail->texture);
                if (texture->bTintDetail)
                    g_bTintSecondLayer = TRUE;
                iLastType = 3;
            } else if (texture->detailType == 3 && texture->detail) {   /* one finer texture */
                if (!g_bUseTnL) {
                    _t3dgGlobals.device.pD3DDevice8->SetTexture(0, texture->texture);
                    _t3dgGlobals.device.pD3DDevice8->SetTexture(1, texture->detail->texture);
                    _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_BLENDDIFFUSEALPHA);
                    g_bDoSingleDetailNow = TRUE;
                    g_fCurrSingleDetailScale = (float)texture->detailScale;
                    iLastType = 2;
                } else {
                    _t3dgGlobals.device.pD3DDevice8->SetTexture(0, texture->texture);
                    if (iLastType != 1) {
                        _t3dgGlobals.device.pD3DDevice8->SetTexture(1, NULL);
                        if (iLastType != 3)
                            _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);
                    }
                    iLastType = 1;
                }
            } else {
                _t3dgGlobals.device.pD3DDevice8->SetTexture(0, texture->texture);
                if (iLastType != 1) {
                    _t3dgGlobals.device.pD3DDevice8->SetTexture(1, NULL);
                    if (iLastType != 3)
                        _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);
                }
                iLastType = 1;
            }
        } else {
            _t3dgGlobals.device.pD3DDevice8->SetTexture(0, NULL);
            if (iLastType != 1) {
                _t3dgGlobals.device.pD3DDevice8->SetTexture(1, NULL);
                if (iLastType != 3)
                    _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);
            }
            iLastType = 1;
        }
        break;
    }
    return 0;
}
