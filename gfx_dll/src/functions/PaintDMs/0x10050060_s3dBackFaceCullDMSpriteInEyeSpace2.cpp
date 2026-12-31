/* 0x10050060 s3dBackFaceCullDMSpriteInEyeSpace2 (named as in the Mac and PPC clients, processSpriteTriangleFacing here before): as
   s3dBackFaceCullWorldDMSprite2 0x10050580, for a DM sprite whose definition was made by s3dDefineDMSprite2 and whose points the
   render context already has as the camera sees them (points): which of its faces are seen (faceSides: 1 from the front, 2 from
   behind) and which points they use (pointsInView: 1), material group by material group. A face the definition does not draw
   (faceDrawn) is not seen; under a one-sided material a face is seen when its corners turn one way around the camera (the cross
   product of two edges against the first corner), under a two-sided one always. Gives 1. */
// COMPILE_FLAGS: /O2
#include <string.h>
#include "PaintDMs.h"
extern "C" {
#include "Dmsprite.h"
#include "Materapi.h"
}

extern "C" int s3dBackFaceCullDMSpriteInEyeSpace2(S3D_DMSPRITEINSTANCE* sprite, T3D_RENDERCONTEXT* context)
{
    S3D_DMSPRITEDEFINITION* definition;
    unsigned char* drawn;
    MaterialDefinition** materials;
    DMMaterialRun* group;
    DMMaterialRun* groupEnd;
    S3D_DMFACE2* face;
    T3D_XYZ* points;
    unsigned char* inView;
    unsigned char* faceSide;
    T3D_XYZ* pa;
    T3D_XYZ* pb;
    T3D_XYZ* pc;
    float edge1x, edge1y, edge1z;
    T3D_XYZ edge2;
    float d;
    unsigned int n;
    unsigned int a;
    unsigned int b;
    unsigned int c;

    definition = sprite->definition;
    drawn = definition->data2->faceDrawn;
    materials = sprite->materialPalette->entries;
    group = definition->data2->faceMaterialGroups;
    points = context->points;
    groupEnd = group + definition->data2->numFaceMaterialGroups;
    inView = context->pointsInView;
    faceSide = context->faceSides;
    face = definition->data2->faces;
    memset(inView, 0, definition->data2->numVertices);
    memset(faceSide, 0, definition->data2->numFaces);
    for (; group < groupEnd; group++) {
        n = group->count;
        if (!materials[group->material]->twoSided) {
            for (; n; n--) {
                if (*drawn) {
                    float normal[3];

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
                    normal[0] = edge2.y * edge1z - edge2.z * edge1y;
                    normal[1] = edge2.z * edge1x - edge2.x * edge1z;
                    normal[2] = edge2.x * edge1y - edge2.y * edge1x;
                    d = normal[0] * pa->x;
                    d += normal[1] * pa->y;
                    d += normal[2] * pa->z;
                    if (d > 0.0f) {
                        *faceSide = 1;
                        inView[a] = 1;
                        inView[b] = 1;
                        inView[c] = 1;
                    }
                }
                drawn++;
                faceSide++;
                face++;
            }
        } else {
            for (; n; n--) {
                if (*drawn) {
                    float normal[3];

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
                    normal[0] = edge2.z * edge1y - edge2.y * edge1z;
                    normal[1] = -(edge2.z * edge1x - edge2.x * edge1z);
                    normal[2] = edge1x * edge2.y - edge2.x * edge1y;
                    d = normal[0] * pa->x;
                    d += normal[1] * pa->y;
                    d += normal[2] * pa->z;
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
                drawn++;
                faceSide++;
                face++;
            }
        }
    }
    return 1;
}
