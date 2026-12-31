/* 0x1004eaf0 s3dProcessDMSpriteInEyeSpace2 (named as in the Mac and PPC clients, renderMeshHighlightedFaces here before): as
   s3dProcessDMSpriteInEyeSpace3, for a DM sprite whose definition was made by s3dDefineDMSprite: its points already turned and lit in
   the render context (points, colors, faceSides), material group by material group, each seen face goes through t3dDeferPolygon with
   its points' places, their UVs moved by the material's (uShift, vShift) when it is textured, and their colors, in the face's order
   when it is seen from the front, the other way round from behind. Gives what the last t3dDeferPolygon gave (1 when none). The colors are
   read as (int&)colors[a].red: with colors[a].red.i, as in s3dProcessDMSpriteInEyeSpace3 0x1004f0e0, the registers come out differently.
   A group whose material has no render method is not drawn. */
// COMPILE_FLAGS: /O2
#include "PaintDMs.h"
extern "C" {
#include "Zoneapi.h"
#include "Dmsprite.h"
#include "Materapi.h"
#include "Renderinfo.h"
}

extern "C" {
void s3dUpdateMaterialPaletteAnimations(S3D_MATERIALPALETTE* palette, T3D_RENDERCONTEXT* context);   /* 0x100508d0 */
int _t3dCreateClippingLists(T3D_RENDERCONTEXT* context, int count);                             /* 0x10042140 */
int _t3dDestroyClippingLists(T3D_RENDERCONTEXT* context);                                       /* 0x10042200 */
}

extern "C" int s3dProcessDMSpriteInEyeSpace2(T3D_WORLD* world, T3D_RENDERCONTEXT* context, S3D_DMSPRITEINSTANCE* sprite)
{
    int saved;
    T3D_XYZ* points;
    T3D_RGBUNION* colors;
    int result;
    S3D_DMSPRITEDEFINITION* definition;
    S3D_MATERIALPALETTE* palette;
    MaterialDefinition** materials;
    float* uvs;
    float uShift;
    float vShift;
    unsigned char* faceSide;
    DMMaterialGroup* group;
    DMMaterialGroup* groupEnd;
    S3D_DMFACE* face;
    S3D_DMFACE* faceEnd;
    MaterialDefinition* material;
    unsigned int method;
    unsigned int a;
    unsigned int b;
    unsigned int c;
    T3DPoint* point;
    T3D_RENDERINFO render;

    saved = context->drawItemIndex;
    points = context->points;
    colors = context->colors;
    result = 1;
    definition = sprite->definition;
    palette = sprite->materialPalette;
    materials = palette->entries;
    uvs = (float*)definition->data->uvs;
    s3dUpdateMaterialPaletteAnimations(palette, context);
    /* A corner cut off by each of the 6 planes gives a triangle up to 9 points. Never so: t3dCreateRenderContext 0x1005ec10 makes room
       for 32. */
    if (context->maxClipVertices < 9) {
        _t3dDestroyClippingLists(context);
        result = _t3dCreateClippingLists(context, 0x19);
        if (result < 0)
            goto done;
    }
    group = definition->data->faceMaterialGroups;
    groupEnd = group + definition->data->numFaceMaterialGroups;
    while (group < groupEnd) {
        material = materials[group->material];
        method = material->renderMethod;
        if (method & 0x80000000)
            method = context->userDefinedRenderMethods[method & 0x7FFFFFFF];
        if (!method) {
            group++;
            continue;
        }
        face = definition->data->faces + group->first;
        faceSide = context->faceSides + group->first;
        faceEnd = face + group->count;
        if (method & 0xFF00) {
            uShift = material->uShift;
            vShift = material->vShift;
            method = method & 0xFFDFFFBF | 0x40000000;      /* the points have their colors: no more light (Renderinfo.h) */
            render.type = 0x37;
            render.simpleSprite = material->simpleSprite;
            render.twoSided = material->twoSided;
            render.kind = 0;
            for (; face < faceEnd; faceSide++, face++) {
                if (*faceSide) {
                    a = face->vertices[0];
                    b = face->vertices[1];
                    c = face->vertices[2];
                    point = context->clipVertA;
                    if (*faceSide == 1) {
                        point->x = points[a].x; point->y = points[a].y; point->z = points[a].z;
                        point->u = uShift + uvs[a * 2]; point->v = vShift + uvs[a * 2 + 1];
                        point->r = (int&)colors[a].red; point->g = (int&)colors[a].green; point->b = (int&)colors[a].blue;
                        point++;
                        point->x = points[b].x; point->y = points[b].y; point->z = points[b].z;
                        point->u = uShift + uvs[b * 2]; point->v = vShift + uvs[b * 2 + 1];
                        point->r = (int&)colors[b].red; point->g = (int&)colors[b].green; point->b = (int&)colors[b].blue;
                        point++;
                        point->x = points[c].x; point->y = points[c].y; point->z = points[c].z;
                        point->u = uShift + uvs[c * 2]; point->v = vShift + uvs[c * 2 + 1];
                        point->r = (int&)colors[c].red; point->g = (int&)colors[c].green; point->b = (int&)colors[c].blue;
                    } else {
                        point->x = points[c].x; point->y = points[c].y; point->z = points[c].z;
                        point->u = uShift + uvs[c * 2]; point->v = vShift + uvs[c * 2 + 1];
                        point->r = (int&)colors[c].red; point->g = (int&)colors[c].green; point->b = (int&)colors[c].blue;
                        point++;
                        point->x = points[b].x; point->y = points[b].y; point->z = points[b].z;
                        point->u = uShift + uvs[b * 2]; point->v = vShift + uvs[b * 2 + 1];
                        point->r = (int&)colors[b].red; point->g = (int&)colors[b].green; point->b = (int&)colors[b].blue;
                        point++;
                        point->x = points[a].x; point->y = points[a].y; point->z = points[a].z;
                        point->u = uShift + uvs[a * 2]; point->v = vShift + uvs[a * 2 + 1];
                        point->r = (int&)colors[a].red; point->g = (int&)colors[a].green; point->b = (int&)colors[a].blue;
                    }
                    result = t3dDeferPolygon(context, NULL, 3, &render, method);
                    if (result > 0)
                        context->polygonCount++;
                    else if (result < 0)
                        goto done;
                }
            }
        } else {
            method = method & 0xFFDFFFBF | 0x40000000;
            render.type = 0x37;
            render.twoSided = material->twoSided;
            render.kind = 0;
            for (; face < faceEnd; faceSide++, face++) {
                if (*faceSide) {
                    unsigned int a, b, c;
                    T3DPoint* point;

                    a = face->vertices[0];
                    b = face->vertices[1];
                    c = face->vertices[2];
                    point = context->clipVertA;
                    if (*faceSide == 1) {
                        point->x = points[a].x; point->y = points[a].y; point->z = points[a].z;
                        point->r = (int&)colors[a].red; point->g = (int&)colors[a].green; point->b = (int&)colors[a].blue;
                        point++;
                        point->x = points[b].x; point->y = points[b].y; point->z = points[b].z;
                        point->r = (int&)colors[b].red; point->g = (int&)colors[b].green; point->b = (int&)colors[b].blue;
                        point++;
                        point->x = points[c].x; point->y = points[c].y; point->z = points[c].z;
                        point->r = (int&)colors[c].red; point->g = (int&)colors[c].green; point->b = (int&)colors[c].blue;
                    } else {
                        point->x = points[c].x; point->y = points[c].y; point->z = points[c].z;
                        point->r = (int&)colors[c].red; point->g = (int&)colors[c].green; point->b = (int&)colors[c].blue;
                        point++;
                        point->x = points[b].x; point->y = points[b].y; point->z = points[b].z;
                        point->r = (int&)colors[b].red; point->g = (int&)colors[b].green; point->b = (int&)colors[b].blue;
                        point++;
                        point->x = points[a].x; point->y = points[a].y; point->z = points[a].z;
                        point->r = (int&)colors[a].red; point->g = (int&)colors[a].green; point->b = (int&)colors[a].blue;
                    }
                    result = t3dDeferPolygon(context, NULL, 3, &render, method);
                    if (result > 0)
                        context->polygonCount++;
                    else if (result < 0)
                        goto done;
                }
            }
        }
        group++;
    }
done:
    context->drawItemIndex = saved;
    return result;
}
