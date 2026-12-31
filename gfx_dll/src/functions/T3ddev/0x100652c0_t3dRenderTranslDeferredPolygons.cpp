/* 0x100652c0 t3dRenderTranslDeferredPolygons: draws what waits and can be seen through: the polygons without a texture, those of each texture,
   the lines, the lines that are added to the picture, the points, and the points that are added. None waits afterwards. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"

extern "C" void t3dRenderTranslDeferredPolygons(void)
{
    T3D_tagBMINFO* texture;

    switch (_t3dgGlobals.device.type) {
    case T3D_DEVICE_D3D:
        _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
        _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
        if (d3d_fog_enabled_mode) {
            _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_FOGENABLE, FALSE);
            d3d_fog_enabled_mode = FALSE;
        }
        if (_t3dgGlobals.device.translPolygons) {
            t3dSelectTexture(NULL);
            t3dRenderTransDeferredTriangleList(_t3dgGlobals.device.translPolygons);
            _t3dgGlobals.device.translPolygons = NULL;
        }
        for (texture = _t3dgGlobals.device.usedTextures; texture; texture = texture->nextUsed) {
            if (texture->translPolygons) {
                t3dSelectTexture(texture);
                t3dRenderTransDeferredTriangleList(texture->translPolygons);
                texture->translPolygons = NULL;
            }
        }
        _t3dgGlobals.device.alphaTriangles += _t3dgGlobals.device.trianglesDrawn;
        _t3dgGlobals.device.trianglesDrawn = 0;
        deferred_trans_polygon_count = 0;
        d3d_trans_vertex_count = 0;
        d3d_trans_vertex_index_count = 0;

        if (d3d_trans_line_vertex_count) {
            t3dSelectTexture(NULL);
            if (d3d_fog_enabled_mode) {
                _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_FOGENABLE, FALSE);
                d3d_fog_enabled_mode = FALSE;
            }
            _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);
            _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_ZWRITEENABLE, FALSE);
            _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
            _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
            _t3dgGlobals.device.pD3DDevice8->SetVertexShader(D3DFVF_T3D);
            _t3dgGlobals.device.pD3DDevice8->DrawPrimitiveUP(D3DPT_LINELIST, d3d_trans_line_vertex_count / 2,
                                                              d3d_trans_line_vertex_table, sizeof(d3d_trans_line_vertex_table[0]));
            d3d_trans_line_vertex_count = 0;
        }
        if (d3d_additive_line_vertex_count) {
            t3dSelectTexture(NULL);
            if (d3d_fog_enabled_mode) {
                _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_FOGENABLE, FALSE);
                d3d_fog_enabled_mode = FALSE;
            }
            _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);
            _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_ZWRITEENABLE, FALSE);
            _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE);
            _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE);
            _t3dgGlobals.device.pD3DDevice8->SetVertexShader(D3DFVF_T3D);
            _t3dgGlobals.device.pD3DDevice8->DrawPrimitiveUP(D3DPT_LINELIST, d3d_additive_line_vertex_count / 2,
                                                              d3d_additive_line_vertex_table, sizeof(d3d_additive_line_vertex_table[0]));
            d3d_additive_line_vertex_count = 0;
        }
        if (d3d_trans_point_vertex_count) {
            t3dSelectTexture(NULL);
            if (d3d_fog_enabled_mode) {
                _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_FOGENABLE, FALSE);
                d3d_fog_enabled_mode = FALSE;
            }
            _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);
            _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_ZWRITEENABLE, FALSE);
            _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
            _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
            _t3dgGlobals.device.pD3DDevice8->SetVertexShader(D3DFVF_T3D);
            _t3dgGlobals.device.pD3DDevice8->DrawPrimitiveUP(D3DPT_POINTLIST, d3d_trans_point_vertex_count,
                                                              d3d_trans_point_vertex_table, sizeof(d3d_trans_point_vertex_table[0]));
            d3d_trans_point_vertex_count = 0;
        }
        if (d3d_additive_point_vertex_count) {
            t3dSelectTexture(NULL);
            if (d3d_fog_enabled_mode) {
                _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_FOGENABLE, FALSE);
                d3d_fog_enabled_mode = FALSE;
            }
            _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);
            _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_ZWRITEENABLE, FALSE);
            _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE);
            _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE);
            _t3dgGlobals.device.pD3DDevice8->SetVertexShader(D3DFVF_T3D);
            _t3dgGlobals.device.pD3DDevice8->DrawPrimitiveUP(D3DPT_POINTLIST, d3d_additive_point_vertex_count,
                                                              d3d_additive_point_vertex_table, sizeof(d3d_additive_point_vertex_table[0]));
            d3d_additive_point_vertex_count = 0;
        }

        _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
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
        deferred_trans_polygon_count = 0;
        d3d_trans_vertex_count = 0;
        d3d_trans_vertex_index_count = 0;
        break;
    }
}
