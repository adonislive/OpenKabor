/* 0x1006b7f0 _t3dRenderDeferred2DItems: draws what was noted for the front of the 3D view and forgets it: the name tags first, which things in
   the view can hide, then the rest in the order it was noted. With bFirst only the first item is drawn, before the 3D view is, so that
   it lies behind it; it is marked as drawn, and the others stay. A name tag that is the first is marked too, but not drawn. In both cases
   the texts that wait for overlays are written on them before (_t3dPrepareDeferredText 0x1006b4a0). */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"

extern "C" void _t3dRenderDeferred2DItems(int bFirst)
{
    if (g_iNumDeferred2DItems > 0) {
        D3DVIEWPORT8 old;
        int i;

        _t3dgGlobals.device.pD3DDevice8->GetViewport(&old);
        _t3dgGlobals.device.pD3DDevice8->SetViewport(&_t3dgGlobals.device.viewport);
        enable_fog(0);
        _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
        _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
        _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
        _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE);
        _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_ZENABLE, D3DZB_FALSE);
        _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_ZWRITEENABLE, FALSE);
        _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(0, D3DTSS_MAGFILTER, D3DTEXF_POINT);
        _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(0, D3DTSS_MINFILTER, D3DTEXF_POINT);
        _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
        t3dSelectTexture(NULL);
        _t3dPrepareDeferredText();
        _t3dClearCached2DPrimSettings();
        if (bFirst) {
            switch (g_aDeferred2DItems[0].type) {
            case 1:
                _t3dRenderDeferred2DPrim(g_aDeferred2DItems[0].index);
                break;
            case 3:
                _t3dRenderDeferredText(g_aDeferred2DItems[0].index);
                break;
            case 2:
                _t3dRenderDeferredOverlay(g_aDeferred2DItems[0].index);
                break;
            case 4:
                _t3dRenderDeferredCachedText(g_aDeferred2DItems[0].index);
                break;
            }
            g_aDeferred2DItems[0].type = -1;
        } else {
            _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_ZENABLE, D3DZB_TRUE);
            _t3dgGlobals.device.pD3DDevice8->SetViewport(&old);
            _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(0, D3DTSS_MAGFILTER, D3DTEXF_LINEAR);
            _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(0, D3DTSS_MINFILTER, D3DTEXF_LINEAR);
            for (i = 0; i < g_iNumDeferred2DItems; i++) {
                if (g_aDeferred2DItems[i].type == 5)
                    _t3dRenderDeferredCachedNameTagText(g_aDeferred2DItems[i].index);
            }
            _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(0, D3DTSS_MAGFILTER, D3DTEXF_POINT);
            _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(0, D3DTSS_MINFILTER, D3DTEXF_POINT);
            _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_ZENABLE, D3DZB_FALSE);
            _t3dgGlobals.device.pD3DDevice8->SetViewport(&_t3dgGlobals.device.viewport);
            for (i = 0; i < g_iNumDeferred2DItems; i++) {
                switch (g_aDeferred2DItems[i].type) {
                case 1:
                    _t3dRenderDeferred2DPrim(g_aDeferred2DItems[i].index);
                    break;
                case 3:
                    _t3dClearCached2DPrimSettings();
                    _t3dRenderDeferredText(g_aDeferred2DItems[i].index);
                    break;
                case 2:
                    _t3dClearCached2DPrimSettings();
                    _t3dRenderDeferredOverlay(g_aDeferred2DItems[i].index);
                    break;
                case 4:
                    _t3dClearCached2DPrimSettings();
                    _t3dRenderDeferredCachedText(g_aDeferred2DItems[i].index);
                    break;
                }
            }
        }
        _t3dClearCached2DPrimSettings();
        _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_ZENABLE, D3DZB_TRUE);
        _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_ZWRITEENABLE, TRUE);
        _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_CULLMODE, D3DCULL_CCW);
        _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE);
        _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ZERO);
        _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
        if (_t3dgGlobals.device.bFogEnabled)
            enable_fog(1);
        _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(0, D3DTSS_MAGFILTER, D3DTEXF_LINEAR);
        _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(0, D3DTSS_MINFILTER, D3DTEXF_LINEAR);
        _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
        _t3dgGlobals.device.pD3DDevice8->SetViewport(&old);
        if (!bFirst)
            clear_all_deferred_2d_items();
    }
}
