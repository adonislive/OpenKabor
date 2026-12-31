/* 0x100680b0 t3dRenderDeferredTriangleList: draws a list of solid triangles with the texture t3dSelectTexture 0x10064cd0 set, in one of four ways:
   just so; drawn again with the second texture over the first (g_bTintSecondLayer); with the second texture mixed into the first
   (g_bDoSingleDetailNow); or, for the triangles of a finer texture, over what is there, at the points their details name (g_bDoDetailNow).
   In the last two the finer texture covers 160 of 255 near the camera, less and less from a depth of 0.99 on, at the end by steps, and nothing
   where the whole triangle is deeper than 0.996. Triangles with flags other than 0 are left out. Gives 0.
   The DLL's own mistake: the last two change a copy of each triangle's points, but once the buffer has 40000 points they change the points
   themselves. One that several triangles share is then scaled more than once, and the finer texture is wrong there. */
// COMPILE_FLAGS: /O2
#include <math.h>
#include <float.h>
#include "T3ddev.h"

/* whether a point of the triangle added last is near enough for the finer texture; our name */
static __inline int is_near(D3DTLVERTEX2* vertices, unsigned short* indices)
{
    return vertices[indices[d3d_render_vertex_index_count - 3]].z < 0.996f
        || vertices[indices[d3d_render_vertex_index_count - 2]].z < 0.996f
        || vertices[indices[d3d_render_vertex_index_count - 1]].z < 0.996f;
}

extern "C" int t3dRenderDeferredTriangleList(T3DDeferredPolygon* list)
{
    int lowest = 0x7FFFFFFF;
    int highest = 0x80000000;
    unsigned short* indices = NULL;
    T3DDeferredPolygon* polygon;

    switch (_t3dgGlobals.device.type) {
    case T3D_DEVICE_D3D:
        if (!g_bDoDetailNow && !g_bDoSingleDetailNow && !g_bTintSecondLayer) {
            g_pD3DIndexBuffer->Lock(0, 0, (BYTE**)&indices, D3DLOCK_DISCARD | D3DLOCK_NOSYSLOCK);
            d3d_render_vertex_index_count = 0;
            for (polygon = list; polygon;) {
                if (polygon->flags == 0) {
                    memcpy(&indices[d3d_render_vertex_index_count], polygon->indices, 3 * sizeof(polygon->indices[0]));
                    d3d_render_vertex_index_count += 3;
                    _t3dgGlobals.device.opaqueTriangles++;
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
                }
                polygon = polygon->next;
                if (d3d_render_vertex_index_count > 2000) {
                    g_pD3DIndexBuffer->Unlock();
                    if (g_bUseSVP == 1)
                        _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_SOFTWAREVERTEXPROCESSING, TRUE);
                    _t3dgGlobals.device.pD3DDevice8->SetVertexShader(D3DFVF_T3D);
                    _t3dgGlobals.device.pD3DDevice8->SetIndices(g_pD3DIndexBuffer, 0);
                    _t3dgGlobals.device.pD3DDevice8->SetStreamSource(0, g_pD3DVertexBuffer, sizeof(D3DTLVERTEX2));
                    _t3dgGlobals.device.pD3DDevice8->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, lowest, highest - lowest + 1, 0,
                                                                             d3d_render_vertex_index_count / 3);
                    if (g_bUseSVP == 1)
                        _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_SOFTWAREVERTEXPROCESSING, FALSE);
                    d3d_render_vertex_index_count = 0;
                    g_pD3DIndexBuffer->Lock(0, 0, (BYTE**)&indices, D3DLOCK_DISCARD | D3DLOCK_NOSYSLOCK);
                    lowest = 0x7FFFFFFF;
                    highest = 0x80000000;
                }
            }
            g_pD3DIndexBuffer->Unlock();
            if (d3d_render_vertex_index_count > 0) {
                if (g_bUseSVP == 1)
                    _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_SOFTWAREVERTEXPROCESSING, TRUE);
                _t3dgGlobals.device.pD3DDevice8->SetVertexShader(D3DFVF_T3D);
                _t3dgGlobals.device.pD3DDevice8->SetIndices(g_pD3DIndexBuffer, 0);
                _t3dgGlobals.device.pD3DDevice8->SetStreamSource(0, g_pD3DVertexBuffer, sizeof(D3DTLVERTEX2));
                _t3dgGlobals.device.pD3DDevice8->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, lowest, highest - lowest + 1, 0, d3d_render_vertex_index_count / 3);
                if (g_bUseSVP == 1)
                    _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_SOFTWAREVERTEXPROCESSING, FALSE);
            }
        } else if (g_bTintSecondLayer == 1) {
            g_pD3DIndexBuffer->Lock(0, 0, (BYTE**)&indices, D3DLOCK_DISCARD | D3DLOCK_NOSYSLOCK);
            d3d_render_vertex_index_count = 0;
            for (polygon = list; polygon; polygon = polygon->next) {
                if (polygon->flags == 0) {
                    memcpy(&indices[d3d_render_vertex_index_count], polygon->indices, 3 * sizeof(polygon->indices[0]));
                    d3d_render_vertex_index_count += 3;
                    _t3dgGlobals.device.opaqueTriangles++;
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
                }
                if (d3d_render_vertex_index_count > 2000) {
                    g_pD3DIndexBuffer->Unlock();
                    if (g_bDoProperTinting == 1)
                        _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_SPECULAR);
                    if (g_bUseSVP == 1)
                        _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_SOFTWAREVERTEXPROCESSING, TRUE);
                    _t3dgGlobals.device.pD3DDevice8->SetVertexShader(D3DFVF_T3D);
                    _t3dgGlobals.device.pD3DDevice8->SetIndices(g_pD3DIndexBuffer, 0);
                    _t3dgGlobals.device.pD3DDevice8->SetStreamSource(0, g_pD3DVertexBuffer, sizeof(D3DTLVERTEX2));
                    _t3dgGlobals.device.pD3DDevice8->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, lowest, highest - lowest + 1, 0,
                                                                             d3d_render_vertex_index_count / 3);
                    _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
                    _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
                    _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
                    _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_MODULATE);
                    _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(1, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
                    _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
                    _t3dgGlobals.device.pD3DDevice8->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, lowest, highest - lowest + 1, 0,
                                                                             d3d_render_vertex_index_count / 3);
                    if (g_bUseSVP == 1)
                        _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_SOFTWAREVERTEXPROCESSING, FALSE);
                    _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(1, D3DTSS_COLORARG2, D3DTA_CURRENT);
                    _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);
                    _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
                    if (g_bDoProperTinting == 1)
                        _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
                    _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE);
                    _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ZERO);
                    _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
                    d3d_render_vertex_index_count = 0;
                    g_pD3DIndexBuffer->Lock(0, 0, (BYTE**)&indices, D3DLOCK_DISCARD | D3DLOCK_NOSYSLOCK);
                    lowest = 0x7FFFFFFF;
                    highest = 0x80000000;
                }
            }
            g_pD3DIndexBuffer->Unlock();
            if (d3d_render_vertex_index_count > 0) {
                if (g_bDoProperTinting == 1)
                    _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_SPECULAR);
                if (g_bUseSVP == 1)
                    _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_SOFTWAREVERTEXPROCESSING, TRUE);
                _t3dgGlobals.device.pD3DDevice8->SetVertexShader(D3DFVF_T3D);
                _t3dgGlobals.device.pD3DDevice8->SetIndices(g_pD3DIndexBuffer, 0);
                _t3dgGlobals.device.pD3DDevice8->SetStreamSource(0, g_pD3DVertexBuffer, sizeof(D3DTLVERTEX2));
                _t3dgGlobals.device.pD3DDevice8->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, lowest, highest - lowest + 1, 0, d3d_render_vertex_index_count / 3);
                _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
                _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
                _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
                _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_MODULATE);
                _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(1, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
                _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
                _t3dgGlobals.device.pD3DDevice8->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, lowest, highest - lowest + 1, 0, d3d_render_vertex_index_count / 3);
                if (g_bUseSVP == 1)
                    _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_SOFTWAREVERTEXPROCESSING, FALSE);
                _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(1, D3DTSS_COLORARG2, D3DTA_CURRENT);
                _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);
                _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
                if (g_bDoProperTinting == 1)
                    _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
                _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE);
                _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ZERO);
                _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
                d3d_render_vertex_index_count = 0;
            }
        } else if (g_bDoSingleDetailNow == 1) {
            D3DTLVERTEX2* vertices;
            int i;
            int from;

            g_pD3DIndexBuffer->Lock(0, 0, (BYTE**)&indices, D3DLOCK_DISCARD | D3DLOCK_NOSYSLOCK);
            vertices = NULL;
            g_pD3DVertexBuffer->Lock(0, 0, (BYTE**)&vertices, D3DLOCK_NOOVERWRITE | D3DLOCK_NOSYSLOCK);
            d3d_render_vertex_index_count = 0;
            for (polygon = list; polygon; polygon = polygon->next) {
                if (polygon->flags == 0) {
                    memcpy(&indices[d3d_render_vertex_index_count], polygon->indices, 3 * sizeof(polygon->indices[0]));
                    d3d_render_vertex_index_count += 3;
                    _t3dgGlobals.device.opaqueTriangles++;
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
                    if (d3d_vertex_count < 40000) {
                        from = indices[d3d_render_vertex_index_count - 3];
                        vertices[d3d_vertex_count] = vertices[from > -1 ? from : 0];
                        d3d_vertex_count++;
                        indices[d3d_render_vertex_index_count - 3] = d3d_vertex_count - 1;
                        from = indices[d3d_render_vertex_index_count - 2];
                        vertices[d3d_vertex_count] = vertices[from > -1 ? from : 0];
                        d3d_vertex_count++;
                        indices[d3d_render_vertex_index_count - 2] = d3d_vertex_count - 1;
                        from = indices[d3d_render_vertex_index_count - 1];
                        vertices[d3d_vertex_count] = vertices[from > -1 ? from : 0];
                        d3d_vertex_count++;
                        indices[d3d_render_vertex_index_count - 1] = d3d_vertex_count - 1;
                        highest = d3d_vertex_count - 1;
                    }
                    if (is_near(vertices, indices)) {
                        for (i = 0; i < 3; i++) {
                            int index = indices[d3d_render_vertex_index_count - 3 + i];

                            vertices[index].tu *= g_fCurrSingleDetailScale;
                            vertices[index].tv *= g_fCurrSingleDetailScale;
                            if (vertices[index].z > 0.99f) {
                                float distance = (vertices[index].z - 0.99f) * 160.0f;
                                int fade;

                                distance *= 80.0f;
                                if (distance > 75.0f)
                                    distance = 155.0f;
                                else if (distance > 70.0f)
                                    distance = 145.0f;
                                else if (distance > 65.0f)
                                    distance = 120.0f;
                                else if (distance > 60.0f)
                                    distance = 100.0f;
                                else if (distance > 50.0f)
                                    distance = 80.0f;
                                fade = 160 - (int)distance;
                                if (fade < 0)
                                    fade = 0;
                                vertices[index].color = (vertices[index].color & 0xFFFFFF) | (fade << 24);
                            } else {
                                vertices[index].color &= 0xA0FFFFFF;
                            }
                        }
                    } else {
                        for (i = 0; i < 3; i++) {
                            int index = indices[d3d_render_vertex_index_count - 3 + i];

                            vertices[index].color &= 0xFFFFFF;
                        }
                    }
                }
                if (d3d_render_vertex_index_count > 2000) {
                    g_pD3DVertexBuffer->Unlock();
                    g_pD3DIndexBuffer->Unlock();
                    if (g_bUseSVP == 1)
                        _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_SOFTWAREVERTEXPROCESSING, TRUE);
                    _t3dgGlobals.device.pD3DDevice8->SetVertexShader(D3DFVF_T3D);
                    _t3dgGlobals.device.pD3DDevice8->SetIndices(g_pD3DIndexBuffer, 0);
                    _t3dgGlobals.device.pD3DDevice8->SetStreamSource(0, g_pD3DVertexBuffer, sizeof(D3DTLVERTEX2));
                    _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_MODULATE);
                    _t3dgGlobals.device.pD3DDevice8->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, lowest, highest - lowest + 1, 0,
                                                                             d3d_render_vertex_index_count / 3);
                    if (g_bUseSVP == 1)
                        _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_SOFTWAREVERTEXPROCESSING, FALSE);
                    _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);
                    d3d_render_vertex_index_count = 0;
                    g_pD3DIndexBuffer->Lock(0, 0, (BYTE**)&indices, D3DLOCK_DISCARD | D3DLOCK_NOSYSLOCK);
                    g_pD3DVertexBuffer->Lock(0, 0, (BYTE**)&vertices, D3DLOCK_NOOVERWRITE | D3DLOCK_NOSYSLOCK);
                    lowest = 0x7FFFFFFF;
                    highest = 0x80000000;
                }
            }
            g_pD3DVertexBuffer->Unlock();
            g_pD3DIndexBuffer->Unlock();
            if (d3d_render_vertex_index_count > 0) {
                if (g_bUseSVP == 1)
                    _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_SOFTWAREVERTEXPROCESSING, TRUE);
                _t3dgGlobals.device.pD3DDevice8->SetVertexShader(D3DFVF_T3D);
                _t3dgGlobals.device.pD3DDevice8->SetIndices(g_pD3DIndexBuffer, 0);
                _t3dgGlobals.device.pD3DDevice8->SetStreamSource(0, g_pD3DVertexBuffer, sizeof(D3DTLVERTEX2));
                _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_MODULATE);
                _t3dgGlobals.device.pD3DDevice8->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, lowest, highest - lowest + 1, 0, d3d_render_vertex_index_count / 3);
                if (g_bUseSVP == 1)
                    _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_SOFTWAREVERTEXPROCESSING, FALSE);
                _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);
            }
        } else {
            D3DTLVERTEX2* vertices;
            int i;
            int from;

            g_pD3DIndexBuffer->Lock(0, 0, (BYTE**)&indices, D3DLOCK_DISCARD | D3DLOCK_NOSYSLOCK);
            vertices = NULL;
            g_pD3DVertexBuffer->Lock(0, 0, (BYTE**)&vertices, D3DLOCK_NOOVERWRITE | D3DLOCK_NOSYSLOCK);
            d3d_render_vertex_index_count = 0;
            for (polygon = list; polygon; polygon = polygon->next) {
                if (polygon->flags == 0) {
                    memcpy(&indices[d3d_render_vertex_index_count], polygon->indices, 3 * sizeof(polygon->indices[0]));
                    d3d_render_vertex_index_count += 3;
                    _t3dgGlobals.device.opaqueTriangles++;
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
                    if (polygon->details != 0.0f && d3d_vertex_count < 40000) {
                        from = indices[d3d_render_vertex_index_count - 3];
                        vertices[d3d_vertex_count] = vertices[from > -1 ? from : 0];
                        d3d_vertex_count++;
                        indices[d3d_render_vertex_index_count - 3] = d3d_vertex_count - 1;
                        from = indices[d3d_render_vertex_index_count - 2];
                        vertices[d3d_vertex_count] = vertices[from > -1 ? from : 0];
                        d3d_vertex_count++;
                        indices[d3d_render_vertex_index_count - 2] = d3d_vertex_count - 1;
                        from = indices[d3d_render_vertex_index_count - 1];
                        vertices[d3d_vertex_count] = vertices[from > -1 ? from : 0];
                        d3d_vertex_count++;
                        indices[d3d_render_vertex_index_count - 1] = d3d_vertex_count - 1;
                        highest = d3d_vertex_count - 1;
                    }
                    if (is_near(vertices, indices)) {
                        float lowestU = FLT_MAX;
                        float lowestV = FLT_MAX;

                        if (polygon->details != 0.0f) {
                            unsigned int detail = *(unsigned int*)&polygon->details;
                            int bShows[3];          /* whether the finer texture shows at each point; else it fades to nothing there */
                            float scale;

                            bShows[0] = (detail >> 23) & 1;
                            bShows[1] = (detail >> 15) & 1;
                            bShows[2] = (detail >> 7) & 1;
                            scale = (float)g_DetailPaletteInfo[((detail >> 24) & 0x7F) - 1].details[(detail >> 16) & 0x7F].scale * 18.0f;
                            for (i = 0; i < 3; i++) {
                                int index = indices[d3d_render_vertex_index_count - 3 + i];

                                vertices[index].tu *= scale;
                                vertices[index].tv *= scale;
                                if (vertices[index].tu < lowestU)
                                    lowestU = vertices[index].tu;
                                if (vertices[index].tv < lowestV)
                                    lowestV = vertices[index].tv;
                                if (vertices[index].z > 0.99f) {
                                    if (bShows[i]) {
                                        float distance = (vertices[index].z - 0.99f) * 160.0f;
                                        int fade;

                                        distance *= 80.0f;
                                        if (distance > 75.0f)
                                            distance = 155.0f;
                                        else if (distance > 70.0f)
                                            distance = 145.0f;
                                        else if (distance > 65.0f)
                                            distance = 120.0f;
                                        else if (distance > 60.0f)
                                            distance = 100.0f;
                                        else if (distance > 50.0f)
                                            distance = 80.0f;
                                        fade = 160 - (int)distance;
                                        if (fade < 0)
                                            fade = 0;
                                        vertices[index].color = (vertices[index].color & 0xFFFFFF) | (fade << 24);
                                    } else {
                                        vertices[index].color &= 0xFFFFFF;
                                    }
                                } else {
                                    if (bShows[i])
                                        vertices[index].color &= 0xA0FFFFFF;
                                    else
                                        vertices[index].color &= 0xFFFFFF;
                                }
                            }
                            lowestU = (float)floor(lowestU);
                            lowestV = (float)floor(lowestV);
                            for (i = 0; i < 3; i++) {
                                int index = indices[d3d_render_vertex_index_count - 3 + i];

                                vertices[index].tu -= lowestU;
                                vertices[index].tv -= lowestV;
                            }
                        } else {
                            for (i = 0; i < 3; i++) {
                                int index = indices[d3d_render_vertex_index_count - 3 + i];

                                vertices[index].tu = 0.0f;
                                vertices[index].tv = 0.0f;
                                vertices[index].color &= 0xFFFFFF;
                            }
                        }
                    } else {
                        for (i = 0; i < 3; i++) {
                            int index = indices[d3d_render_vertex_index_count - 3 + i];

                            vertices[index].tu = 0.0f;
                            vertices[index].tv = 0.0f;
                            vertices[index].color &= 0xFFFFFF;
                        }
                    }
                }
                if (d3d_render_vertex_index_count > 2000) {
                    g_pD3DVertexBuffer->Unlock();
                    g_pD3DIndexBuffer->Unlock();
                    if (g_bUseSVP == 1)
                        _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_SOFTWAREVERTEXPROCESSING, TRUE);
                    _t3dgGlobals.device.pD3DDevice8->SetVertexShader(D3DFVF_T3D);
                    _t3dgGlobals.device.pD3DDevice8->SetIndices(g_pD3DIndexBuffer, 0);
                    _t3dgGlobals.device.pD3DDevice8->SetStreamSource(0, g_pD3DVertexBuffer, sizeof(D3DTLVERTEX2));
                    _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
                    _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
                    _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
                    _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
                    _t3dgGlobals.device.pD3DDevice8->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, lowest, highest - lowest + 1, 0,
                                                                             d3d_render_vertex_index_count / 3);
                    if (g_bUseSVP == 1)
                        _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_SOFTWAREVERTEXPROCESSING, FALSE);
                    _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE);
                    _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ZERO);
                    _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
                    _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
                    d3d_render_vertex_index_count = 0;
                    g_pD3DIndexBuffer->Lock(0, 0, (BYTE**)&indices, D3DLOCK_DISCARD | D3DLOCK_NOSYSLOCK);
                    g_pD3DVertexBuffer->Lock(0, 0, (BYTE**)&vertices, D3DLOCK_NOOVERWRITE | D3DLOCK_NOSYSLOCK);
                    lowest = 0x7FFFFFFF;
                    highest = 0x80000000;
                }
            }
            g_pD3DVertexBuffer->Unlock();
            g_pD3DIndexBuffer->Unlock();
            if (d3d_render_vertex_index_count > 0) {
                if (g_bUseSVP == 1)
                    _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_SOFTWAREVERTEXPROCESSING, TRUE);
                _t3dgGlobals.device.pD3DDevice8->SetVertexShader(D3DFVF_T3D);
                _t3dgGlobals.device.pD3DDevice8->SetIndices(g_pD3DIndexBuffer, 0);
                _t3dgGlobals.device.pD3DDevice8->SetStreamSource(0, g_pD3DVertexBuffer, sizeof(D3DTLVERTEX2));
                _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
                _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
                _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
                _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
                _t3dgGlobals.device.pD3DDevice8->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, lowest, highest - lowest + 1, 0, d3d_render_vertex_index_count / 3);
                if (g_bUseSVP == 1)
                    _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_SOFTWAREVERTEXPROCESSING, FALSE);
                _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
                _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE);
                _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ZERO);
                _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
            }
        }
        break;
    }
    return 0;
}
