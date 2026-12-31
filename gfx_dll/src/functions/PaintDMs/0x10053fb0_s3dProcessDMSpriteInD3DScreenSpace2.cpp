/* 0x10053fb0 s3dProcessDMSpriteInD3DScreenSpace2 (named as in the Mac and PPC clients, processSpecialEffects_10053fb0 here before):
   puts the faces of a DM sprite definition (one made by s3dDefineDMSprite2) that can be seen (context->faceSides) on the lists of triangles
   that wait to be drawn, material group by material group, with the render method of each group's material; the finer
   textures of a detail palette as with t3dDeferPolygon. 0 when the lists are full even after they were drawn, else 1. The world is not used.
   The DLL's own mistake, as in t3dDeferPolygon 0x10066740: the test for room in deferred_polygon_table (15000) counts one place for each face,
   not the up to three more for the finer textures, so with the table nearly full those are written past its end. And when the lists are drawn
   between two groups, the vertex buffer counts as empty (d3d_vertex_count is 0), though the faces still to come use the vertices this
   definition has in it: the next sprite writes over them before those faces are drawn. */
// COMPILE_FLAGS: /O2
#include "PaintDMs.h"
#include "Dmsprite.h"
#include "Materapi.h"
#include "Ssprite.h"

extern "C" void t3dMarkTextureAsUsedThisFrame(T3D_tagBMINFO* texture);                          /* 0x10065030 */

extern "C" int s3dProcessDMSpriteInD3DScreenSpace2(T3D_WORLD* world, T3D_RENDERCONTEXT* context, S3D_DMSPRITEDEFINITION* definition,
        S3D_MATERIALPALETTE* palette)
{
    int result = 1;
    MaterialDefinition** materials = palette->entries;
    DMSpriteData2* data = definition->data2;
    DMMaterialRun* group = data->faceMaterialGroups;
    DMMaterialRun* groupEnd = group + data->numFaceMaterialGroups;
    S3D_DMFACE2* face = NULL;
    unsigned int* vertexIndex = (unsigned int*)context->pointVertexIndexes;
    face = data->faces;
    unsigned char* side = context->faceSides;
    S3D_PVERTEX2* points = data->vertices;

    while (group < groupEnd) {
        MaterialDefinition* material = materials[group->material];
        unsigned int count = group->count;
        unsigned int method = material->renderMethod;
        S3D_DMFACE2* faceEnd;
        int bTransparent, bAlphaTest, bTextured, bAdditive, bWireframe;
        int facing;
        T3D_tagBMINFO* texture;
        unsigned int blend;
        unsigned short* indices;
        unsigned short* start;
        int written;

        if (method & 0x80000000)
            method = context->userDefinedRenderMethods[method & 0x7FFFFFFF];
        if (!method) {
            face += count;
            side += count;
            group++;
            continue;
        }
        faceEnd = face + count;
        bTransparent = method & 0x1000000;
        bAlphaTest = method & 0x80;
        bWireframe = (method & 3) == 2;
        bTextured = (method & 0xFF00) != 0;
        bAdditive = method & 0x100000;
        if (bTextured)
            texture = *((SimpleSprite*)material->simpleSprite)->currentBMInfo;
        else
            texture = NULL;
        blend = 0;
        if (bWireframe)
            blend |= 1;
        if (bTransparent)
            if (bAdditive)
                blend |= 4;
            else
                blend |= 2;
        if (bAlphaTest)
            blend |= 8;
        if (bAlphaTest || bTransparent) {
            T3DDeferredPolygon* deferred;

            if (deferred_trans_polygon_count + count >= 15000) {
                _RenderD3DXMeshes(0);
                _t3dRenderBuffer(0);
                t3dRenderDeferredPolygons();
                t3dRenderTransDeferredPolygons();
                _RenderD3DXMeshes(1);
                _t3dRenderBuffer(1);
                t3dRenderTranslDeferredPolygons();
                if (deferred_trans_polygon_count + count >= 15000)
                {
                    result = 0;
                    break;
                }
            }
            indices = &d3d_trans_vertex_index_table[d3d_trans_vertex_index_count];
            start = indices;
            deferred = &deferred_trans_polygon_table[deferred_trans_polygon_count];
            for (; face < faceEnd; side++, face++) {
                facing = *side;
                if (facing) {
                    unsigned int p0 = face->vertices[0];        /* the three points of the face */
                    unsigned int p1 = face->vertices[1];
                    unsigned int p2 = face->vertices[2];

                    deferred->flags = blend;
                    deferred->pointCount = 3;
                    deferred->texture = texture;
                    deferred->indices = indices;
                    deferred->details = 0;
                    if (bTextured) {
                        if (blend == 8) {
                            deferred->next = texture->transPolygons;
                            texture->transPolygons = deferred;
                        } else {
                            deferred->next = texture->translPolygons;
                            texture->translPolygons = deferred;
                        }
                    } else {
                        deferred->next = _t3dgGlobals.device.translPolygons;
                        _t3dgGlobals.device.translPolygons = deferred;
                    }
                    if (facing == 1) {
                        *indices++ = (unsigned short)vertexIndex[p0];
                        *indices++ = (unsigned short)vertexIndex[p1];
                        *indices++ = (unsigned short)vertexIndex[p2];
                    } else {
                        *indices++ = (unsigned short)vertexIndex[p2];
                        *indices++ = (unsigned short)vertexIndex[p1];
                        *indices++ = (unsigned short)vertexIndex[p0];
                    }
                    deferred++;
                    deferred_trans_polygon_count++;
                    context->polygonCount++;
                }
            }
            written = indices - start;
            if (written && bTextured)
                t3dMarkTextureAsUsedThisFrame(texture);
            d3d_trans_vertex_index_count += written;
        } else {
            T3DDeferredPolygon* deferred;
            int marked = 0;

            if (deferred_polygon_count + count >= 15000) {
                t3dRenderDeferredPolygons();
                if (deferred_polygon_count + count >= 15000)
                {
                    result = 0;
                    break;
                }
            }
            indices = &d3d_vertex_index_table[d3d_vertex_index_count];
            start = indices;
            deferred = &deferred_polygon_table[deferred_polygon_count];
            for (; face < faceEnd; side++, face++) {
                facing = *side;
                if (facing) {
                    unsigned int p0 = face->vertices[0];        /* the three points of the face */
                    unsigned int p1 = face->vertices[1];
                    unsigned int p2 = face->vertices[2];

                    deferred->flags = blend;
                    deferred->pointCount = 3;
                    deferred->indices = indices;
                    deferred->texture = texture;
                    deferred->details = 0;
                    if (bTextured) {
                        if (texture->bDetailPalette == 1) {
                            unsigned int detailPalette = texture->detailPalette;

                            if (texture == g_DetailPaletteInfo[detailPalette].texture && g_DetailPaletteInfo[detailPalette].texture) {
                                int height = g_DetailPaletteInfo[detailPalette].height;
                                int width = g_DetailPaletteInfo[detailPalette].width;
                                unsigned char a, b, c;
                                DWORD details;

                                a = g_DetailPaletteInfo[detailPalette].map[((unsigned int)(int)((float)height * points[p0].v) % height) * width
                                    + (unsigned int)(int)((float)width * points[p0].u) % width];
                                b = g_DetailPaletteInfo[detailPalette].map[((unsigned int)(int)((float)height * points[p1].v) % height) * width
                                    + (unsigned int)(int)((float)width * points[p1].u) % width];
                                c = g_DetailPaletteInfo[detailPalette].map[((unsigned int)(int)((float)height * points[p2].v) % height) * width
                                    + (unsigned int)(int)((float)width * points[p2].u) % width];
                                deferred->details = 0;
                                deferred->next = texture->polygons;
                                texture->polygons = deferred;
                                marked = 1;
                                if (a < g_DetailPaletteInfo[detailPalette].count) {
                                    int detail0, detail1, detail2;

                                    deferred++;
                                    deferred_polygon_count++;
                                    deferred->flags = blend;
                                    deferred->pointCount = 3;
                                    deferred->indices = indices;
                                    detail0 = a | 0x80;
                                    detail1 = b == a ? a | 0x80 : a;
                                    detail2 = c == a ? a | 0x80 : a;
                                    details = T3D_DETAIL_MAKE(detailPalette + 1, detail0, detail1, detail2);
                                    deferred->details = *(float*)&details;
                                    deferred->texture = g_DetailPaletteInfo[detailPalette].details[a].texture;
                                    deferred->next = g_DetailPaletteInfo[detailPalette].details[a].texture->polygons;
                                    g_DetailPaletteInfo[detailPalette].details[a].texture->polygons = deferred;
                                    t3dMarkTextureAsUsedThisFrame(g_DetailPaletteInfo[detailPalette].details[a].texture);
                                }
                                if (b != a && b < g_DetailPaletteInfo[detailPalette].count) {
                                    int detail1, detail2;

                                    deferred++;
                                    deferred_polygon_count++;
                                    deferred->flags = blend;
                                    deferred->pointCount = 3;
                                    deferred->indices = indices;
                                    detail1 = b | 0x80;
                                    detail2 = b == c ? b | 0x80 : b;
                                    details = T3D_DETAIL_MAKE(detailPalette + 1, b, detail1, detail2);
                                    deferred->details = *(float*)&details;
                                    deferred->texture = g_DetailPaletteInfo[detailPalette].details[b].texture;
                                    deferred->next = g_DetailPaletteInfo[detailPalette].details[b].texture->polygons;
                                    g_DetailPaletteInfo[detailPalette].details[b].texture->polygons = deferred;
                                    t3dMarkTextureAsUsedThisFrame(g_DetailPaletteInfo[detailPalette].details[b].texture);
                                }
                                if (c != a && c != b && c < g_DetailPaletteInfo[detailPalette].count) {
                                    int detail2;

                                    deferred++;
                                    deferred_polygon_count++;
                                    deferred->flags = blend;
                                    deferred->pointCount = 3;
                                    deferred->indices = indices;
                                    detail2 = c | 0x80;
                                    details = T3D_DETAIL_MAKE(detailPalette + 1, c, c, detail2);
                                    deferred->details = *(float*)&details;
                                    deferred->texture = g_DetailPaletteInfo[detailPalette].details[c].texture;
                                    deferred->next = g_DetailPaletteInfo[detailPalette].details[c].texture->polygons;
                                    g_DetailPaletteInfo[detailPalette].details[c].texture->polygons = deferred;
                                    t3dMarkTextureAsUsedThisFrame(g_DetailPaletteInfo[detailPalette].details[c].texture);
                                }
                            } else {
                                deferred->next = texture->polygons;
                                texture->polygons = deferred;
                                marked = 1;
                            }
                        } else {
                            deferred->next = texture->polygons;
                            texture->polygons = deferred;
                            marked = 1;
                        }
                    } else {
                        deferred->next = _t3dgGlobals.device.polygons;
                        _t3dgGlobals.device.polygons = deferred;
                    }
                    if (facing == 1) {
                        *indices++ = (unsigned short)vertexIndex[p0];
                        *indices++ = (unsigned short)vertexIndex[p1];
                        *indices++ = (unsigned short)vertexIndex[p2];
                    } else {
                        *indices++ = (unsigned short)vertexIndex[p2];
                        *indices++ = (unsigned short)vertexIndex[p1];
                        *indices++ = (unsigned short)vertexIndex[p0];
                    }
                    deferred++;
                    deferred_polygon_count++;
                    context->polygonCount++;
                }
            }
            written = indices - start;
            if (written && bTextured && marked)
                t3dMarkTextureAsUsedThisFrame(texture);
            d3d_vertex_index_count += written;
        }
        group++;
    }
    return result;
}
