/* 0x10053560 s3dTransformDMSpriteToD3DScreenSpace2 (named as in the Mac and PPC clients, processSpecialEffects_10053560 here before):
   makes the screen vertices of the points of a DM sprite definition (one made by s3dDefineDMSprite2), point material group by point
   material group, in the vertex buffer of the opaque or of the transparent triangles as the group material's render method says;
   context->pointVertexIndexes gets which screen vertex each point became. Draws and empties a buffer that is full, and stops at a
   group that does not fit even then. The DLL's own mistake: a buffer that is emptied between two groups loses the vertices of the groups
   before, whose faces are only put on the lists afterwards and so get others. That takes more than 20000 points, though:
   t3dCheckRenderTables 0x10064be0 has made room for fewer before. */
// COMPILE_FLAGS: /O2
#include "PaintDMs.h"
#include "Dmsprite.h"
#include "Materapi.h"
#include "Ssprite.h"
extern "C" {
#include "RenderFunctions.h"
}

extern "C" {
D3DTLVERTEX2* s3dPTransformDMSpriteToD3DScreenSpaceText1_C(int count, int index, unsigned char* used, T3D_XYZ* point,
        S3D_PVERTEX2* coord, T3D_RGBUNION* color, T3D_D3DSCREENSPACECOEF* view, D3DTLVERTEX2* to, int* indexes);
D3DTLVERTEX2* s3dPTransformDMSpriteToD3DScreenSpaceText1_Ca(int count, int index, unsigned char* used,
        T3D_XYZ* point, S3D_PVERTEX2* coord, T3D_RGBUNION* color, T3D_RGBUNION* specular,
        T3D_D3DSCREENSPACECOEF* view, D3DTLVERTEX2* to, int* indexes);
D3DTLVERTEX2* s3dPTransformDMSpriteToD3DScreenSpaceText2_C(int count, int index, unsigned char* used,
        T3D_XYZ* point, S3D_PVERTEX2* coord, T3D_RGBUNION* color, T3D_D3DSCREENSPACECOEF* view,
        D3DTLVERTEX2* to, int* indexes);
D3DTLVERTEX2* s3dPTransformDMSpriteToD3DScreenSpaceText2_Ca(int count, int index, unsigned char* used,
        T3D_XYZ* point, S3D_PVERTEX2* coord, T3D_RGBUNION* color, T3D_RGBUNION* specular,
        T3D_D3DSCREENSPACECOEF* view, D3DTLVERTEX2* to, int* indexes);
}

extern "C" void s3dTransformDMSpriteToD3DScreenSpace2(S3D_DMSPRITEDEFINITION* definition, S3D_MATERIALPALETTE* palette,
        T3D_RENDERCONTEXT* context)
{
    T3D_D3DSCREENSPACECOEF view;
    D3DTLVERTEX2* buffer;
    D3DTLVERTEX2* transBuffer;
    DMSpriteData2* data;
    DMMaterialRun* group;
    DMMaterialRun* groupEnd;
    S3D_PVERTEX2* coord;
    unsigned char* inView;
    int* indexes;
    MaterialDefinition** materials;
    T3D_XYZ* points;
    T3D_RGBUNION* colors;
    T3D_RGBUNION* specular;

    view.scaleX = context->scaleX;
    view.scaleY = context->scaleY;
    view.scaleZ = context->scaleZ;
    view.nearZ = context->nearZ;
    view.centerX = view.scaleX + context->left;
    view.centerY = view.scaleY + context->top;
    view.fogScale = _t3dgGlobals.device.fogScale;
    view.fogStart = _t3dgGlobals.device.fogStart;
    data = definition->data2;
    group = data->vertexMaterialGroups;
    groupEnd = group + data->numVertexMaterialGroups;
    materials = palette->entries;
    points = context->points;
    coord = data->vertices;
    colors = context->colors;
    specular = context->specularColors;
    inView = context->pointsInView;
    indexes = (int*)context->pointVertexIndexes;

    if (d3d_vertex_count > 0) {
        g_pD3DVertexBuffer->Lock(0, 0, (BYTE**)&buffer, D3DLOCK_NOOVERWRITE | D3DLOCK_NOSYSLOCK);
        buffer += d3d_vertex_count;
    } else
        g_pD3DVertexBuffer->Lock(0, 0, (BYTE**)&buffer, D3DLOCK_DISCARD | D3DLOCK_NOSYSLOCK);
    if (d3d_trans_vertex_count > 0) {
        g_pD3DTransVertexBuffer->Lock(0, 0, (BYTE**)&transBuffer, D3DLOCK_NOOVERWRITE | D3DLOCK_NOSYSLOCK);
        transBuffer += d3d_trans_vertex_count;
    } else
        g_pD3DTransVertexBuffer->Lock(0, 0, (BYTE**)&transBuffer, D3DLOCK_DISCARD | D3DLOCK_NOSYSLOCK);

    while (group < groupEnd) {
        MaterialDefinition* material = materials[group->material];
        unsigned int count = group->count;
        unsigned int method = material->renderMethod;
        int bTransparent, bAlphaTest, bTextured, bAdditive;
        T3D_tagBMINFO* texture;
        D3DTLVERTEX2* start;
        D3DTLVERTEX2* end;
        unsigned int index;

        if (method & 0x80000000)
            method = context->userDefinedRenderMethods[method & 0x7FFFFFFF];
        if (!method) {
            points += count;
            coord += count;
            colors += count;
            specular += count;
            inView += count;
            indexes += count;
            group++;
            continue;
        }
        bTransparent = method & 0x1000000;
        bAlphaTest = method & 0x80;
        bTextured = (method & 0xFF00) != 0;
        bAdditive = method & 0x100000;
        if (bTextured)
            texture = *((SimpleSprite*)material->simpleSprite)->currentBMInfo;
        else
            texture = NULL;
        if (!bAlphaTest && !bTransparent) {
            if (count + d3d_vertex_count > 20000) {
                g_pD3DVertexBuffer->Unlock();
                t3dRenderDeferredPolygons();
                g_pD3DVertexBuffer->Lock(0, 0, (BYTE**)&buffer, D3DLOCK_DISCARD | D3DLOCK_NOSYSLOCK);
                if (count + d3d_vertex_count > 20000)
                    break;
            }
            index = d3d_vertex_count;
            start = end = buffer;
            view.alpha = 255;
        } else {
            if (count + d3d_trans_vertex_count > 20000) {
                _RenderD3DXMeshes(0);
                _t3dRenderBuffer(0);
                if (d3d_vertex_count > 0) {
                    g_pD3DVertexBuffer->Unlock();
                    t3dRenderDeferredPolygons();
                    g_pD3DVertexBuffer->Lock(0, 0, (BYTE**)&buffer, D3DLOCK_DISCARD | D3DLOCK_NOSYSLOCK);
                }
                g_pD3DTransVertexBuffer->Unlock();
                t3dRenderTransDeferredPolygons();
                _RenderD3DXMeshes(1);
                _t3dRenderBuffer(1);
                t3dRenderTranslDeferredPolygons();
                g_pD3DTransVertexBuffer->Lock(0, 0, (BYTE**)&transBuffer, D3DLOCK_DISCARD | D3DLOCK_NOSYSLOCK);
                if (count + d3d_trans_vertex_count > 20000)
                    break;
            }
            start = end = transBuffer;
            index = d3d_trans_vertex_count;
            if (!bTransparent)
                view.alpha = 255;
            else {
                if (bAdditive)
                    view.alpha = (((method >> 16) & 0xF) + 1) * 255 / 16;
                else
                    view.alpha = ((method >> 16) & 0xF) * 255 / 16;
            }
        }
        if (bTextured) {
            view.uOffset = material->uShift;
            view.vOffset = material->vShift;
            if (!bAdditive) {
                if (texture && texture->bTintDetail)
                    end = s3dPTransformDMSpriteToD3DScreenSpaceText1_Ca(count, index, inView, points, coord, colors, specular, &view, end, indexes);
                else
                    end = s3dPTransformDMSpriteToD3DScreenSpaceText1_C(count, index, inView, points, coord, colors, &view, end, indexes);
            } else {
                if (texture && texture->bTintDetail)
                    end = s3dPTransformDMSpriteToD3DScreenSpaceText2_Ca(count, index, inView, points, coord, colors, specular, &view, end,
                                                                    indexes);
                else
                    end = s3dPTransformDMSpriteToD3DScreenSpaceText2_C(count, index, inView, points, coord, colors, &view, end, indexes);
            }
        } else if (!bAdditive)
            end = s3dTransformDMSpriteToD3DScreenSpaceSolid1(count, index, inView, points, colors, &view, end, indexes);
        else
            end = s3dTransformDMSpriteToD3DScreenSpaceSolid2(count, index, inView, points, colors, &view, end, indexes);
        if (!bAlphaTest && !bTransparent) {
            d3d_vertex_count += end - start;
            buffer = end;
        } else {
            d3d_trans_vertex_count += end - start;
            transBuffer = end;
        }
        points += count;
        coord += count;
        colors += count;
        specular += count;
        inView += count;
        indexes += count;
        group++;
    }
    g_pD3DVertexBuffer->Unlock();
    g_pD3DTransVertexBuffer->Unlock();
}
