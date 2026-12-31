/* 0x10069680 t3dRenderTransDeferredTriangleList: draws a list of triangles with holes or that can be seen through, those with the same flags
   together: 8 alone: only the points whose alpha is above g_iRTDTLAlphaRef; 4: added to the picture, without fog; others are mixed with it by
   their alpha. Gives 0. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"

extern "C" int t3dRenderTransDeferredTriangleList(T3DDeferredPolygon* list)
{
    int lowest = 0x7FFFFFFF;
    int highest = 0x80000000;
    unsigned short* indices = NULL;

    switch (_t3dgGlobals.device.type) {
    case T3D_DEVICE_D3D:
        while (list) {
            T3DDeferredPolygon* polygon = list;
            T3DDeferredPolygon* next;
            unsigned int flags;

            list = NULL;                                    /* those of other kinds, for the next time */
            d3d_render_vertex_index_count = 0;
            if (polygon) {
                flags = polygon->flags;
                if (flags == 8) {
                    _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_GREATER);
                    _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_ALPHATESTENABLE, TRUE);
                    _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_ALPHAREF, g_iRTDTLAlphaRef);
                } else {
                    _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_ALWAYS);
                    _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);
                    _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_ZWRITEENABLE, FALSE);
                }
                if (flags & 4) {
                    _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE);
                    _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE);
                } else {
                    _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
                    _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
                }
                if (flags != 8) {
                    if (_t3dgGlobals.device.bDisableAlphaFog)
                        enable_fog(0);
                    else if (flags & 4)
                        enable_fog(0);
                    else if (_t3dgGlobals.device.bFogEnabled)
                        enable_fog(1);
                } else {
                    if (_t3dgGlobals.device.bFogEnabled)
                        enable_fog(1);
                }
                g_pD3DTransIndexBuffer->Lock(0, 0, (BYTE**)&indices, D3DLOCK_DISCARD | D3DLOCK_NOSYSLOCK);
                while (polygon) {
                    next = polygon->next;
                    if (polygon->flags == flags) {
                        memcpy(&indices[d3d_render_vertex_index_count], polygon->indices, 3 * sizeof(polygon->indices[0]));
                        d3d_render_vertex_index_count += 3;
                        _t3dgGlobals.device.trianglesDrawn++;
                        if (polygon->indices[0] < lowest)
                            lowest = polygon->indices[0];
                        if (polygon->indices[0] > highest)
                            highest = polygon->indices[0];
                        if (polygon->indices[1] < lowest)
                            lowest = polygon->indices[1];
                        if (polygon->indices[1] > highest)
                            highest = polygon->indices[1];
                        if (polygon->indices[2] < lowest)
                            lowest = polygon->indices[2];
                        if (polygon->indices[2] > highest)
                            highest = polygon->indices[2];
                    } else {
                        if (list) {
                            polygon->next = list;
                            list = polygon;
                        } else {
                            polygon->next = NULL;
                            list = polygon;
                        }
                    }
                    if (d3d_render_vertex_index_count > 2000) {
                        g_pD3DTransIndexBuffer->Unlock();
                        if (g_bUseSVP == 1)
                            _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_SOFTWAREVERTEXPROCESSING, TRUE);
                        _t3dgGlobals.device.pD3DDevice8->SetVertexShader(D3DFVF_T3D);
                        _t3dgGlobals.device.pD3DDevice8->SetIndices(g_pD3DTransIndexBuffer, 0);
                        _t3dgGlobals.device.pD3DDevice8->SetStreamSource(0, g_pD3DTransVertexBuffer, sizeof(D3DTLVERTEX2));
                        _t3dgGlobals.device.pD3DDevice8->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, lowest, highest - lowest + 1, 0,
                                                                                 d3d_render_vertex_index_count / 3);
                        if (g_bUseSVP == 1)
                            _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_SOFTWAREVERTEXPROCESSING, FALSE);
                        d3d_render_vertex_index_count = 0;
                        g_pD3DTransIndexBuffer->Lock(0, 0, (BYTE**)&indices, D3DLOCK_DISCARD | D3DLOCK_NOSYSLOCK);
                        lowest = 0x7FFFFFFF;
                        highest = 0x80000000;
                    }
                    polygon = next;
                }
                g_pD3DTransIndexBuffer->Unlock();
                if (d3d_render_vertex_index_count > 0) {
                    if (g_bUseSVP == 1)
                        _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_SOFTWAREVERTEXPROCESSING, TRUE);
                    _t3dgGlobals.device.pD3DDevice8->SetVertexShader(D3DFVF_T3D);
                    _t3dgGlobals.device.pD3DDevice8->SetIndices(g_pD3DTransIndexBuffer, 0);
                    _t3dgGlobals.device.pD3DDevice8->SetStreamSource(0, g_pD3DTransVertexBuffer, sizeof(D3DTLVERTEX2));
                    _t3dgGlobals.device.pD3DDevice8->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, lowest, highest - lowest + 1, 0,
                                                                             d3d_render_vertex_index_count / 3);
                    if (g_bUseSVP == 1)
                        _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_SOFTWAREVERTEXPROCESSING, FALSE);
                    d3d_render_vertex_index_count = 0;
                    lowest = 0x7FFFFFFF;
                    highest = 0x80000000;
                }
            }
        }
        break;
    }
    return 0;
}
