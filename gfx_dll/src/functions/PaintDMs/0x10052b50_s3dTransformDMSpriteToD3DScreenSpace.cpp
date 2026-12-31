/* 0x10052b50 s3dTransformDMSpriteToD3DScreenSpace (named as in the Mac and PPC clients, processVerticesForRendering here before):
   makes the screen vertices of the points of a DM sprite (one whose definition was made by s3dDefineDMSprite), point material group by
   point material group, in the vertex buffer of the opaque or of the transparent triangles as the group material's render method says;
   context->pointVertexIndexes gets which screen vertex each point became. Draws and empties a buffer that is full, and stops at a
   group that does not fit even then. The DLL's own mistake: bAdditive is only set for a transparent group. For another one it is
   whatever was there before, and so it is left to chance which of two functions makes the vertices; the colors of the second are one step
   of 255 darker, which nobody sees. Another one: a buffer that is emptied between two groups loses the vertices of the groups before, whose
   faces are only put on the lists afterwards and so get others. That takes more than 20000 points, though: t3dCheckRenderTables 0x10064be0
   has made room for fewer before.
   s3dTransformDMSpriteToD3DScreenSpace2 (0x10053560) is the same for a definition made by s3dDefineDMSprite2. */
// COMPILE_FLAGS: /O2
#include "PaintDMs.h"
#include "Dmsprite.h"
#include "Materapi.h"
extern "C" {
#include "RenderFunctions.h"
}

extern "C" void s3dTransformDMSpriteToD3DScreenSpace(S3D_DMSPRITEINSTANCE* sprite, T3D_RENDERCONTEXT* context)
{
    T3D_D3DSCREENSPACECOEF view;
    D3DTLVERTEX2* buffer;
    D3DTLVERTEX2* transBuffer;
    S3D_DMSPRITEDEFINITION* definition;
    MaterialDefinition** materials;
    DMVertexMaterialGroup* group;
    DMVertexMaterialGroup* groupEnd;

    view.scaleX = context->scaleX;
    view.scaleY = context->scaleY;
    view.centerX = view.scaleX + context->left;
    view.scaleZ = context->scaleZ;
    view.nearZ = context->nearZ;
    view.centerY = view.scaleY + context->top;
    view.fogScale = _t3dgGlobals.device.fogScale;
    view.fogStart = _t3dgGlobals.device.fogStart;
    definition = sprite->definition;
    group = definition->data->vertexMaterialGroups;
    groupEnd = group + definition->data->numVertexMaterialGroups;
    materials = sprite->materialPalette->entries;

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
        MaterialDefinition* material = materials[group->group.material];
        unsigned int count = group->group.count;
        unsigned int method = material->renderMethod;
        unsigned int first;
        T3D_XYZ* points;
        T3D_UV* coord;
        T3D_RGBUNION* colors;
        unsigned char* inView;
        int* indexes;
        int bTransparent, bAlphaTest, bAdditive;
        D3DTLVERTEX2* start;
        D3DTLVERTEX2* end;
        unsigned int index;

        if (method & 0x80000000)
            method = context->userDefinedRenderMethods[method & 0x7FFFFFFF];
        if (!method) {
            group++;
            continue;
        }
        first = group->group.first;
        points = context->points + first;
        coord = definition->data->uvs + first;
        colors = context->colors + first;
        inView = context->pointsInView + first;
        indexes = (int*)context->pointVertexIndexes + first;
        bTransparent = method & 0x1000000;
        bAlphaTest = method & 0x80;
        if (!bAlphaTest && !bTransparent) {
            if (d3d_vertex_count + count > 20000) {
                g_pD3DVertexBuffer->Unlock();
                t3dRenderDeferredPolygons();
                g_pD3DVertexBuffer->Lock(0, 0, (BYTE**)&buffer, D3DLOCK_DISCARD | D3DLOCK_NOSYSLOCK);
                if (d3d_vertex_count + count > 20000)
                    break;
            }
            index = d3d_vertex_count;
            end = start = buffer;
            view.alpha = 255;
        } else {
            if (d3d_trans_vertex_count + count > 20000) {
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
                if (d3d_trans_vertex_count + count > 20000)
                    break;
            }
            start = end = transBuffer;
            index = d3d_trans_vertex_count;
            if (!bTransparent)
                view.alpha = 255;
            else {
                bAdditive = method & 0x100000;
                if (method & 0x100000)
                    view.alpha = (((method >> 16) & 0xF) + 1) * 255 / 16;
                else
                    view.alpha = ((method >> 16) & 0xF) * 255 / 16;
            }
        }
        if (method & 0xFF00) {
            view.uOffset = material->uShift;
            view.vOffset = material->vShift;
            if (!bAdditive)
                end = s3dTransformDMSpriteToD3DScreenSpaceText1(count, index, inView, points, coord, colors, &view, end, indexes);
            else
                end = s3dTransformDMSpriteToD3DScreenSpaceText2(count, index, inView, points, coord, colors, &view, end, indexes);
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
        group++;
    }
    g_pD3DVertexBuffer->Unlock();
    g_pD3DTransVertexBuffer->Unlock();
}
