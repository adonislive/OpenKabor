/* 0x1004fd50 s3dBackFaceCullDMSpriteInEyeSpace (named as in the Mac and PPC clients, processMeshFacesForRendering here before): as
   s3dBackFaceCullDMSpriteInWorldSpace 0x10050370, but with each face's normal worked out from its points as they are now, not with the
   definition's planes: for a DM sprite whose definition was made by s3dDefineDMSprite, which of its faces are seen (the render context's
   faceSides: 1 from the front, 2 from behind) and which points they use (pointsInView: 1), material group by material group, from the
   context's transformed points; a face left out at this detail is not seen; under a one-sided material a face is seen when its normal faces
   the eye, under a two-sided one always. Gives 1. */
// COMPILE_FLAGS: /O2
#include <string.h>
#include "PaintDMs.h"
extern "C" {
#include "Dmsprite.h"
#include "Materapi.h"
}

extern "C" int s3dBackFaceCullDMSpriteInEyeSpace(S3D_DMSPRITEINSTANCE* sprite, T3D_RENDERCONTEXT* context)
{
    S3D_DMSPRITEDEFINITION* definition;
    MaterialDefinition** materials;
    T3D_XYZ* points;
    unsigned char* inView;
    DMMaterialGroup* group;
    DMMaterialGroup* groupEnd;
    unsigned char* faceSide;
    S3D_DMFACE* face;
    T3D_XYZ* pa;
    T3D_XYZ* pb;
    T3D_XYZ* pc;
    float edge1x, edge1y, edge1z;
    T3D_XYZ edge2;
    T3D_XYZ normal;
    float d;
    unsigned int n;
    unsigned int a;
    unsigned int b;
    unsigned int c;

    definition = sprite->definition;
    materials = sprite->materialPalette->entries;
    points = context->points;
    inView = context->pointsInView;
    faceSide = context->faceSides;
    group = definition->data->faceMaterialGroups;
    groupEnd = group + definition->data->numFaceMaterialGroups;
    memset(inView, 0, definition->data->numVertices);
    memset(faceSide, 0, definition->data->numFaces);
    for (; group < groupEnd; group++) {
        n = group->count;
        face = definition->data->faces + group->first;
        faceSide = context->faceSides + group->first;
        if (!materials[group->material]->twoSided) {
            for (; n; n--) {
                if (!(face->flags & 1)) {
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
                    normal.x = edge2.z * edge1y - edge2.y * edge1z;
                    normal.y = -(edge2.z * edge1x - edge2.x * edge1z);
                    normal.z = edge1x * edge2.y - edge2.x * edge1y;
                    d = normal.y * pa->y;
                    d += normal.x * pa->x;
                    d += normal.z * pa->z;
                    if (-d > 0.0f) {
                        *faceSide = 1;
                        inView[a] = 1;
                        inView[b] = 1;
                        inView[c] = 1;
                    }
                }
                faceSide++;
                face++;
            }
        } else {
            for (; n; n--) {
                if (!(face->flags & 1)) {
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
                    normal.x = edge2.z * edge1y - edge2.y * edge1z;
                    normal.y = -(edge2.z * edge1x - edge2.x * edge1z);
                    normal.z = edge1x * edge2.y - edge2.x * edge1y;
                    d = normal.y * pa->y;
                    d += normal.x * pa->x;
                    d += normal.z * pa->z;
                    if (-d > 0.0f) {
                        *faceSide = 1;
                        inView[a] = 1;
                        inView[b] = 1;
                        inView[c] = 1;
                    } else {
                        *faceSide = 2;
                        inView[a] = 1;
                        inView[b] = 1;
                        inView[c] = 1;
                    }
                }
                faceSide++;
                face++;
            }
        }
    }
    return 1;
}
