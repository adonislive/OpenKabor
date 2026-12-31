/* 0x10050e20 s3dProcessDMSprite (named as in the Mac and PPC clients, renderStaticMesh_10050e20 here before): draws a DM sprite made
   by s3dDefineDMSprite (the context's sprite; s3dPaintRegionDMSprite 0x10049f70 has put its points and normals in spriteVertices and
   spriteNormals and the camera's place in cameraPosition) face by face through t3dDeferPolygon: each face that is not left out, whose
   material draws, and that faces the camera or is two-sided, with its texture's UVs and with the colors of the sprite's DM RGB track,
   or else of the definition; with neither, with its points' normals when the render method asks for them (0x20), or else, when it asks for
   lights (0x200040, Renderinfo.h), with the face's own normal in context->normal, turned to the camera's side. Gives what the last
   t3dDeferPolygon gave (1 when none).
   The DLL's own mistake: of a two-sided face seen from behind, the first and the last corner get each other's normal (with method 0x20,
   without colors). */
/* The forms that decide the order of the instructions, the registers and the stack slots:
   - An empty function stands in front (notFirst below): this one was not the first in its file. The first is compiled a little
     differently: there the last corner's normal is copied by one shared piece of code, in the DLL by two.
   - The reads at the top stand in the DLL's order, result = 1 among them; c, a and b start at 0 as in s3dProcessDMSpriteInEyeSpace4
   0x1004f6f0.
   - pa, pb and pc are set in this order before the first edge (as in s3dBackFaceCullDMSpriteInEyeSpace 0x1004fd50): they give a * 12 and
     b * 12 their registers and c its early read.
   - render.kind is set last: render is the function's own, not the block's.
   - Each arm reads the list of points itself (the DLL has that read between the test and the jump).
   - The normals are copied as whole vectors, the turned round ones field by field.
   - In the second loop, which turns the points in place, in is read first and end comes from in.
   In the arms of a face seen from behind the DLL gives corner c the normal of a and corner a the normal of c. */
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
float t3dFloatSqrt(float x);                                                                    /* 0x1007c220 */
}

/* This one was not the first function in its file; the first is compiled a little differently (here: equal ends of two branches are
   shared), so an empty function stands in front of it; the linker leaves it out. */
__inline void notFirst(void) { }
extern void notFirst(void);

extern "C" int s3dProcessDMSprite(T3D_WORLD* world, T3D_RENDERCONTEXT* context)
{
    int saved = context->drawItemIndex;
    float ox = context->minusCameraX;
    float oy = context->minusCameraY;
    float oz = context->minusCameraZ;
    float ex = context->cameraPosition.x;
    float ey = context->cameraPosition.y;
    float ez = context->cameraPosition.z;
    float m02 = context->worldToEye[0][2];
    float m12 = context->worldToEye[1][2];
    float m22 = context->worldToEye[2][2];
    int result = 1;
    S3D_DMSPRITEINSTANCE* sprite = (S3D_DMSPRITEINSTANCE*)context->sprite;
    float m00 = context->worldToClipX[0];
    float m10 = context->worldToClipX[1];
    S3D_DMSPRITEDEFINITION* definition = sprite->definition;
    float m20 = context->worldToClipX[2];
    float m01 = context->worldToClipY[0];
    float m11 = context->worldToClipY[1];
    T3D_XYZ* points = context->spriteVertices;
    float m21 = context->worldToClipY[2];
    T3D_XYZ* normals = context->spriteNormals;
    T3D_UV* uvs = definition->data->uvs;
    T3D_RGB* colors;
    unsigned int i;
    T3D_RENDERINFO render;
    S3D_DMFACE* face;
    MaterialDefinition* material;
    unsigned int method;
    unsigned short a, b, c;
    T3D_XYZ *pa, *pb, *pc;
    float edge1x, edge1y, edge1z;
    T3D_XYZ edge2;
    T3D_XYZ normal;
    float dist;
    float d;
    T3D_UV *uvA, *uvB, *uvC;
    T3D_XYZ *nA, *nB, *nC;
    T3D_RGB *cA, *cB, *cC;
    T3DPoint* point;

    c = 0;
    a = 0;
    b = 0;
    if (sprite->dmRGBTrack)
        colors = (T3D_RGB*)sprite->dmRGBTrack->definition->frames[sprite->dmRGBTrack->timing.currentFrame];
    else
        colors = (T3D_RGB*)definition->data->rgbColors;
    s3dUpdateMaterialPaletteAnimations(sprite->materialPalette, context);
    for (i = 0; i < definition->data->numFaces; i++) {
        face = &definition->data->faces[i];
        if (face->flags & 1)
            continue;
        material = sprite->materialPalette->entries[face->material];
        method = material->renderMethod;
        if (method & 0x80000000)
            method = context->userDefinedRenderMethods[method & 0x7FFFFFFF];
        if (method) {
            a = face->vertices[0];
            b = face->vertices[1];
            c = face->vertices[2];
            pa = &points[a];
            pb = &points[b];
            pc = &points[c];
            edge1x = pb->x - pa->x;
            edge1y = pb->y - pa->y;
            edge1z = pb->z - pa->z;
            edge2.x = pc->x - pb->x;
            edge2.y = pc->y - pb->y;
            edge2.z = pc->z - pb->z;
            normal.x = edge2.y * edge1z - edge2.z * edge1y;
            normal.y = -(edge2.x * edge1z - edge2.z * edge1x);
            normal.z = edge2.x * edge1y - edge2.y * edge1x;
            dist = -(normal.x * pa->x + normal.y * pa->y + normal.z * pa->z);
            d = normal.x * ex + normal.y * ey + normal.z * ez + dist;

            if (d > 0.0f || material->twoSided) {
                render.type = 0x37;
                render.constantIntensity = material->constantIntensity;
                render.ambientScaler = material->ambientScalar;
                render.pen = material->pen;
                render.field_48 = material->field_28;
                render.simpleSprite = material->simpleSprite;
                render.twoSided = material->twoSided;
                render.kind = 0;
                if (method & 0xFF00) {
                    method = (method & 0xFFFF04FF) | 0x400;
                    uvA = &uvs[a];
                    uvB = &uvs[b];
                    uvC = &uvs[c];
                }
                if (method & 0x20) {
                    if (normals) {
                        nA = &normals[a];
                        nB = &normals[b];
                        nC = &normals[c];
                    } else
                        method &= ~0x20;
                }
                if (colors) {
                    cA = &colors[a];
                    cB = &colors[b];
                    cC = &colors[c];
                    method = (method & 0xFFDFFFBF) | 0x40000000;
                } else
                    method &= ~0x40000000;
                /* A corner cut off by each of the 6 planes gives a triangle up to 9 points. Never so: t3dCreateRenderContext 0x1005ec10 makes room
                   for 32. */
                if (context->maxClipVertices < 9) {
                    _t3dDestroyClippingLists(context);
                    result = _t3dCreateClippingLists(context, 0x19);
                    if (result < 0)
                        goto done;
                }
                if ((method & 0x200040) && !(method & 0x20)) {
                    float length = t3dFloatSqrt(normal.x * normal.x + normal.y * normal.y + normal.z * normal.z);

                    if (length > 0.0f) {
                        normal.x /= length;
                        normal.y /= length;
                        normal.z /= length;
                    }
                    if (d > 0.0f) {
                        context->normal.x = normal.x;
                        context->normal.y = normal.y;
                        context->normal.z = normal.z;
                    } else {
                        context->normal.x = -normal.x;
                        context->normal.y = -normal.y;
                        context->normal.z = -normal.z;
                    }
                }
                if (!(method & 0x40000000)) {
                    T3DPoint *in, *out, *end;

                    if (!(method & 0x20)) {
                        if ((method & 0xFF00) == 0x400) {
                            if (d > 0.0f) {
                                point = context->clipVertWorld;
                                point->x = pa->x; point->y = pa->y; point->z = pa->z;
                                point->u = uvA->u; point->v = uvA->v;
                                point++;
                                point->x = pb->x; point->y = pb->y; point->z = pb->z;
                                point->u = uvB->u; point->v = uvB->v;
                                point++;
                                point->x = pc->x; point->y = pc->y; point->z = pc->z;
                                point->u = uvC->u; point->v = uvC->v;
                            } else {
                                point = context->clipVertWorld;
                                point->x = pc->x; point->y = pc->y; point->z = pc->z;
                                point->u = uvC->u; point->v = uvC->v;
                                point++;
                                point->x = pb->x; point->y = pb->y; point->z = pb->z;
                                point->u = uvB->u; point->v = uvB->v;
                                point++;
                                point->x = pa->x; point->y = pa->y; point->z = pa->z;
                                point->u = uvA->u; point->v = uvA->v;
                            }
                        } else {
                            if (d > 0.0f) {
                                point = context->clipVertWorld;
                                point->x = pa->x; point->y = pa->y; point->z = pa->z;
                                point++;
                                point->x = pb->x; point->y = pb->y; point->z = pb->z;
                                point++;
                                point->x = pc->x; point->y = pc->y; point->z = pc->z;
                            } else {
                                point = context->clipVertWorld;
                                point->x = pc->x; point->y = pc->y; point->z = pc->z;
                                point++;
                                point->x = pb->x; point->y = pb->y; point->z = pb->z;
                                point++;
                                point->x = pa->x; point->y = pa->y; point->z = pa->z;
                            }
                        }
                    } else if (!(method & 0x400)) {
                        if (d > 0.0f) {
                            point = context->clipVertWorld;
                            point->x = pa->x; point->y = pa->y; point->z = pa->z;
                            point->normal = *nA;
                            point++;
                            point->x = pb->x; point->y = pb->y; point->z = pb->z;
                            point->normal = *nB;
                            point++;
                            point->x = pc->x; point->y = pc->y; point->z = pc->z;
                            point->normal = *nC;
                        } else {
                            point = context->clipVertWorld;
                            point->x = pc->x; point->y = pc->y; point->z = pc->z;
                            point->normal.x = -nA->x; point->normal.y = -nA->y; point->normal.z = -nA->z;
                            point++;
                            point->x = pb->x; point->y = pb->y; point->z = pb->z;
                            point->normal.x = -nB->x; point->normal.y = -nB->y; point->normal.z = -nB->z;
                            point++;
                            point->x = pa->x; point->y = pa->y; point->z = pa->z;
                            point->normal.x = -nC->x; point->normal.y = -nC->y; point->normal.z = -nC->z;
                        }
                    } else {
                        if (d > 0.0f) {
                            point = context->clipVertWorld;
                            point->x = pa->x; point->y = pa->y; point->z = pa->z;
                            point->u = uvA->u; point->v = uvA->v;
                            point->normal = *nA;
                            point++;
                            point->x = pb->x; point->y = pb->y; point->z = pb->z;
                            point->u = uvB->u; point->v = uvB->v;
                            point->normal = *nB;
                            point++;
                            point->x = pc->x; point->y = pc->y; point->z = pc->z;
                            point->u = uvC->u; point->v = uvC->v;
                            point->normal = *nC;
                        } else {
                            point = context->clipVertWorld;
                            point->x = pc->x; point->y = pc->y; point->z = pc->z;
                            point->u = uvC->u; point->v = uvC->v;
                            point->normal.x = -nA->x; point->normal.y = -nA->y; point->normal.z = -nA->z;
                            point++;
                            point->x = pb->x; point->y = pb->y; point->z = pb->z;
                            point->u = uvB->u; point->v = uvB->v;
                            point->normal.x = -nB->x; point->normal.y = -nB->y; point->normal.z = -nB->z;
                            point++;
                            point->x = pa->x; point->y = pa->y; point->z = pa->z;
                            point->u = uvA->u; point->v = uvA->v;
                            point->normal.x = -nC->x; point->normal.y = -nC->y; point->normal.z = -nC->z;
                        }
                    }
                    in = context->clipVertWorld;
                    out = context->clipVertA;
                    for (end = out + 3; out < end; out++, in++) {
                        float x = ox + in->x;
                        float y = oy + in->y;
                        float z = oz + in->z;

                        out->x = x * m00 + y * m10 + z * m20;
                        out->y = x * m01 + y * m11 + z * m21;
                        out->z = x * m02 + y * m12 + z * m22;
                    }
                } else {
                    T3DPoint *in, *out, *end;

                    if ((method & 0xFF00) == 0x400) {
                        if (d > 0.0f) {
                            point = context->clipVertA;
                            point->x = pa->x; point->y = pa->y; point->z = pa->z;
                            point->u = uvA->u; point->v = uvA->v;
                            point->r = cA->r; point->g = cA->g; point->b = cA->b;
                            point++;
                            point->x = pb->x; point->y = pb->y; point->z = pb->z;
                            point->u = uvB->u; point->v = uvB->v;
                            point->r = cB->r; point->g = cB->g; point->b = cB->b;
                            point++;
                            point->x = pc->x; point->y = pc->y; point->z = pc->z;
                            point->u = uvC->u; point->v = uvC->v;
                            point->r = cC->r; point->g = cC->g; point->b = cC->b;
                        } else {
                            point = context->clipVertA;
                            point->x = pc->x; point->y = pc->y; point->z = pc->z;
                            point->u = uvC->u; point->v = uvC->v;
                            point->r = cC->r; point->g = cC->g; point->b = cC->b;
                            point++;
                            point->x = pb->x; point->y = pb->y; point->z = pb->z;
                            point->u = uvB->u; point->v = uvB->v;
                            point->r = cB->r; point->g = cB->g; point->b = cB->b;
                            point++;
                            point->x = pa->x; point->y = pa->y; point->z = pa->z;
                            point->u = uvA->u; point->v = uvA->v;
                            point->r = cA->r; point->g = cA->g; point->b = cA->b;
                        }
                    } else {
                        if (d > 0.0f) {
                            point = context->clipVertA;
                            point->x = pa->x; point->y = pa->y; point->z = pa->z;
                            point->r = cA->r; point->g = cA->g; point->b = cA->b;
                            point++;
                            point->x = pb->x; point->y = pb->y; point->z = pb->z;
                            point->r = cB->r; point->g = cB->g; point->b = cB->b;
                            point++;
                            point->x = pc->x; point->y = pc->y; point->z = pc->z;
                            point->r = cC->r; point->g = cC->g; point->b = cC->b;
                        } else {
                            point = context->clipVertA;
                            point->x = pc->x; point->y = pc->y; point->z = pc->z;
                            point->r = cC->r; point->g = cC->g; point->b = cC->b;
                            point++;
                            point->x = pb->x; point->y = pb->y; point->z = pb->z;
                            point->r = cB->r; point->g = cB->g; point->b = cB->b;
                            point++;
                            point->x = pa->x; point->y = pa->y; point->z = pa->z;
                            point->r = cA->r; point->g = cA->g; point->b = cA->b;
                        }
                    }
                    in = context->clipVertA;
                    out = context->clipVertA;
                    for (end = in + 3; out < end; out++, in++) {
                        float x = ox + in->x;
                        float y = oy + in->y;
                        float z = oz + in->z;

                        out->x = x * m00 + y * m10 + z * m20;
                        out->y = x * m01 + y * m11 + z * m21;
                        out->z = x * m02 + y * m12 + z * m22;
                    }
                }
                result = t3dDeferPolygon(context, NULL, 3, &render, method);
                if (result > 0)
                    context->polygonCount++;
                else if (result < 0)
                    goto done;
            }
        }
    }
done:
    context->drawItemIndex = saved;
    return result;
}
