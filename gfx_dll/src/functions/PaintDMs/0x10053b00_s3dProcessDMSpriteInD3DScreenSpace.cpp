/* 0x10053b00 s3dProcessDMSpriteInD3DScreenSpace (named as in the Mac and PPC clients, processMeshSpecialEffects here before): as
   s3dProcessDMSpriteInD3DScreenSpace2 (0x10053fb0), for a DM sprite whose definition was made by s3dDefineDMSprite: puts the faces
   that can be seen (context->faceSides) on the lists of triangles that wait to be drawn, material group by material group, with the
   render method of each group's material. 0 when the lists are full even after they were drawn, else 1. The world is not used.
   The DLL's own mistake, as there: when the lists are drawn between two groups, the vertex buffer counts as empty, though the faces still to
   come use the vertices this sprite has in it. Here that comes only when its faces just fill a list (15000) or are more than that. */
// COMPILE_FLAGS: /O2
#include "PaintDMs.h"
#include "Dmsprite.h"
#include "Materapi.h"
#include "Ssprite.h"

extern "C" void t3dMarkTextureAsUsedThisFrame(T3D_tagBMINFO* texture);                          /* 0x10065030 */

extern "C" int s3dProcessDMSpriteInD3DScreenSpace(T3D_WORLD* world, T3D_RENDERCONTEXT* context, S3D_DMSPRITEINSTANCE* sprite)
{
    int result = 1;
    S3D_DMSPRITEDEFINITION* definition = sprite->definition;
    MaterialDefinition** materials = sprite->materialPalette->entries;
    DMMaterialGroup* group = definition->data->faceMaterialGroups;
    unsigned int* vertexIndex = (unsigned int*)context->pointVertexIndexes;
    DMMaterialGroup* groupEnd = group + definition->data->numFaceMaterialGroups;

    while (group < groupEnd) {
        MaterialDefinition* material = materials[group->material];
        unsigned int method = material->renderMethod;
        S3D_DMFACE* face;
        S3D_DMFACE* faceEnd;
        unsigned char* side;
        unsigned int first;
        unsigned int count;
        int bTransparent, bAlphaTest, bTextured, bAdditive, bWireframe;
        int facing;
        T3D_tagBMINFO* texture;
        unsigned int blend;
        unsigned short* indices;
        unsigned short* start;
        int written;
        unsigned int p0, p1, p2;        /* the three points of a face */

        if (method & 0x80000000)
            method = context->userDefinedRenderMethods[method & 0x7FFFFFFF];
        if (!method) {
            group++;
            continue;
        }
        first = group->first;
        face = definition->data->faces;
        count = group->count;
        face += first;
        side = context->faceSides + first;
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
        if (bTransparent) {
            if (bAdditive)
                blend |= 4;
            else
                blend |= 2;
        }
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
                    p0 = face->vertices[0];
                    p1 = face->vertices[1];
                    p2 = face->vertices[2];

                    deferred->flags = blend;
                    deferred->pointCount = 3;
                    deferred->indices = indices;
                    deferred->texture = texture;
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
                    p0 = face->vertices[0];
                    p1 = face->vertices[1];
                    p2 = face->vertices[2];

                    deferred->flags = blend;
                    deferred->pointCount = 3;
                    deferred->indices = indices;
                    deferred->texture = texture;
                    deferred->details = 0;
                    if (bTextured) {
                        deferred->next = texture->polygons;
                        texture->polygons = deferred;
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
            if (written && bTextured)
                t3dMarkTextureAsUsedThisFrame(texture);
            d3d_vertex_index_count += written;
        }
        group++;
    }
    return result;
}
