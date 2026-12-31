/* 0x1004f6f0 s3dProcessDMSpriteInEyeSpace4 (named as in the Mac and PPC clients, renderMeshTriangles_1004f6f0 here before): draws a DM
   sprite whose definition was made by s3dDefineDMSprite2, its points already turned and lit in the render context (points, colors, the
   clip codes pointClipFlags, faceSides): material group by material group, each seen face whose points are not all outside one plane
   goes through t3dDeferPolygon with its points' places, their UVs moved by the material's (uShift, vShift) when it is textured, and
   their colors, in the face's order when it is seen from the front, the other way round from behind. For each face context->clipFlags is
   set to the planes any of its points is outside of, which are all it has to be cut by. Gives what the last t3dDeferPolygon gave (1 when
   none). A group whose material number is not in the palette takes the palette's first material; one whose material has no render method is
   not drawn. */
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

extern "C" int s3dProcessDMSpriteInEyeSpace4(T3D_WORLD* world, T3D_RENDERCONTEXT* context, S3D_DMSPRITEDEFINITION* definition, S3D_MATERIALPALETTE* palette)
{
    int saved;
    T3D_XYZ* points;
    T3D_RGBUNION* colors;
    MaterialDefinition** materials;
    S3D_PVERTEX2* meshPoints;
    unsigned char* codes;
    unsigned char* code;
    int result;
    float uShift;
    float vShift;
    unsigned char* faceSide;
    DMMaterialRun* group;
    DMMaterialRun* groupEnd;
    S3D_DMFACE2* face;
    S3D_DMFACE2* faceEnd;
    MaterialDefinition* material;
    unsigned int method;
    unsigned int count;
    unsigned int a;
    unsigned int b;
    unsigned int c;
    unsigned char clip;
    T3DPoint* point;
    T3D_RENDERINFO render;

    saved = context->drawItemIndex;
    points = context->points;
    colors = context->colors;
    materials = palette->entries;
    result = 1;
    uShift = 0.0f;
    vShift = 0.0f;
    meshPoints = definition->data2->vertices;
    c = 0;
    a = 0;
    b = 0;
    codes = (unsigned char*)context->pointClipFlags;
    s3dUpdateMaterialPaletteAnimations(palette, context);
    /* A corner cut off by each of the 6 planes gives a triangle up to 9 points. Never so: t3dCreateRenderContext 0x1005ec10 makes room
       for 32. */
    if (context->maxClipVertices < 9) {
        _t3dDestroyClippingLists(context);
        result = _t3dCreateClippingLists(context, 0x19);
        if (result < 0)
            goto done;
    }
    group = definition->data2->faceMaterialGroups;
    groupEnd = group + definition->data2->numFaceMaterialGroups;
    face = definition->data2->faces;
    faceSide = context->faceSides;
    while (group < groupEnd) {
        if (group->material > 0 && group->material < palette->numEntries)
            material = materials[group->material];
        else
            material = materials[0];
        count = group->count;
        if (material)
            method = material->renderMethod;
        else
            method = 0;
        if (method & 0x80000000)
            method = context->userDefinedRenderMethods[method & 0x7FFFFFFF];
        if (!method) {
            face += count;
            faceSide += count;
            group++;
        } else {
        faceEnd = face + count;
        if (method & 0xFF00) {
            if (material) {
                uShift = material->uShift;
                vShift = material->vShift;
            }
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
                    code = codes;
                    clip = code[b];
                    if (clip >= 0)                  /* always: clip is unsigned; without the test c2 puts the terms in its own order */
                        clip &= code[a];
                    if (!(clip & code[c])) {
                        point = context->clipVertA;
                        if (*faceSide == 1) {
                            point->x = points[a].x; point->y = points[a].y; point->z = points[a].z;
                            point->u = uShift + meshPoints[a].u; point->v = vShift + meshPoints[a].v;
                            point->r = colors[a].red.i; point->g = colors[a].green.i; point->b = colors[a].blue.i;
                            point++;
                            point->x = points[b].x; point->y = points[b].y; point->z = points[b].z;
                            point->u = uShift + meshPoints[b].u; point->v = vShift + meshPoints[b].v;
                            point->r = colors[b].red.i; point->g = colors[b].green.i; point->b = colors[b].blue.i;
                            point++;
                            point->x = points[c].x; point->y = points[c].y; point->z = points[c].z;
                            point->u = uShift + meshPoints[c].u; point->v = vShift + meshPoints[c].v;
                            point->r = colors[c].red.i; point->g = colors[c].green.i; point->b = colors[c].blue.i;
                        } else {
                            point->x = points[c].x; point->y = points[c].y; point->z = points[c].z;
                            point->u = uShift + meshPoints[c].u; point->v = vShift + meshPoints[c].v;
                            point->r = colors[c].red.i; point->g = colors[c].green.i; point->b = colors[c].blue.i;
                            point++;
                            point->x = points[b].x; point->y = points[b].y; point->z = points[b].z;
                            point->u = uShift + meshPoints[b].u; point->v = vShift + meshPoints[b].v;
                            point->r = colors[b].red.i; point->g = colors[b].green.i; point->b = colors[b].blue.i;
                            point++;
                            point->x = points[a].x; point->y = points[a].y; point->z = points[a].z;
                            point->u = uShift + meshPoints[a].u; point->v = vShift + meshPoints[a].v;
                            point->r = colors[a].red.i; point->g = colors[a].green.i; point->b = colors[a].blue.i;
                        }
                        context->clipFlags = codes[a] | codes[b] | codes[c];
                        result = t3dDeferPolygon(context, NULL, 3, &render, method);
                        if (result > 0)
                            context->polygonCount++;
                        else if (result < 0)
                            goto done;
                    }
                }
            }
        } else {
            method = method & 0xFFDFFFBF | 0x40000000;
            render.type = 0x37;
            render.twoSided = material->twoSided;
            render.kind = 0;
            for (; face < faceEnd; faceSide++, face++) {
                if (*faceSide) {

                    a = face->vertices[0];
                    b = face->vertices[1];
                    c = face->vertices[2];
                    code = codes;
                    clip = code[b];
                    if (clip >= 0)                  /* always: clip is unsigned; without the test c2 puts the terms in its own order */
                        clip &= code[a];
                    if (!(clip & code[c])) {
                        point = context->clipVertA;
                        if (*faceSide == 1) {
                            point->x = points[a].x; point->y = points[a].y; point->z = points[a].z;
                            point->r = colors[a].red.i; point->g = colors[a].green.i; point->b = colors[a].blue.i;
                            point++;
                            point->x = points[b].x; point->y = points[b].y; point->z = points[b].z;
                            point->r = colors[b].red.i; point->g = colors[b].green.i; point->b = colors[b].blue.i;
                            point++;
                            point->x = points[c].x; point->y = points[c].y; point->z = points[c].z;
                            point->r = colors[c].red.i; point->g = colors[c].green.i; point->b = colors[c].blue.i;
                        } else {
                            point->x = points[c].x; point->y = points[c].y; point->z = points[c].z;
                            point->r = colors[c].red.i; point->g = colors[c].green.i; point->b = colors[c].blue.i;
                            point++;
                            point->x = points[b].x; point->y = points[b].y; point->z = points[b].z;
                            point->r = colors[b].red.i; point->g = colors[b].green.i; point->b = colors[b].blue.i;
                            point++;
                            point->x = points[a].x; point->y = points[a].y; point->z = points[a].z;
                            point->r = colors[a].red.i; point->g = colors[a].green.i; point->b = colors[a].blue.i;
                        }
                        context->clipFlags = codes[a] | codes[b] | codes[c];
                        result = t3dDeferPolygon(context, NULL, 3, &render, method);
                        if (result > 0)
                            context->polygonCount++;
                        else if (result < 0)
                            goto done;
                    }
                }
            }
        }
        group++;
        }
    }
done:
    context->drawItemIndex = saved;
    return result;
}
