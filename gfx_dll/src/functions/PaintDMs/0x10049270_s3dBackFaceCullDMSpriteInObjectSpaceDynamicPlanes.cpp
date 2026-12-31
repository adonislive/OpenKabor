/* 0x10049270 s3dBackFaceCullDMSpriteInObjectSpaceDynamicPlanes (named as in the Mac and PPC clients, processMeshFacesVisibility here
   before): as s3dBackFaceCullDMSpriteInEyeSpace 0x1004fd50, for a DM sprite whose definition was made by s3dDefineDMSprite, with the
   definition's own points (vertices) and the point eye (in the sprite's own space): which of its faces are seen from eye (faceSides: 1
   from the front, 2 from behind) and which points they use (pointsInView: 1), material group by material group. A face left out at
   this detail is not seen; under a one-sided material a face is seen when eye is in front of its plane, under a two-sided one always.
   Gives 1. The number of the group's first face needs a local: without it the registers differ. */
// COMPILE_FLAGS: /O2
#include <string.h>
#include "PaintDMs.h"
extern "C" {
#include "Dmsprite.h"
#include "Materapi.h"
}

extern "C" int s3dBackFaceCullDMSpriteInObjectSpaceDynamicPlanes(S3D_DMSPRITEINSTANCE* sprite, T3D_XYZ* eye, T3D_RENDERCONTEXT* context)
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
    float normal[3];
    float d;
    unsigned int first;
    unsigned int n;
    unsigned int a;
    unsigned int b;
    unsigned int c;

    definition = sprite->definition;
    materials = sprite->materialPalette->entries;
    points = definition->data->vertices;
    inView = context->pointsInView;
    faceSide = context->faceSides;
    group = definition->data->faceMaterialGroups;
    groupEnd = group + definition->data->numFaceMaterialGroups;
    memset(inView, 0, definition->data->numVertices);
    memset(faceSide, 0, definition->data->numFaces);
    for (; group < groupEnd; group++) {
        first = group->first;
        n = group->count;
        face = definition->data->faces + first;
        faceSide = context->faceSides + first;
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
                    normal[0] = edge2.y * edge1z - edge2.z * edge1y;
                    normal[1] = -(edge2.x * edge1z - edge2.z * edge1x);
                    normal[2] = edge2.x * edge1y - edge2.y * edge1x;
                    d = normal[0] * pa->x;
                    d += normal[1] * pa->y;
                    d += normal[2] * pa->z;
                    d = -d;
                    if (d + normal[2] * eye->z + normal[1] * eye->y + normal[0] * eye->x > 0.0f) {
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
                    normal[0] = edge2.y * edge1z - edge2.z * edge1y;
                    normal[1] = -(edge2.x * edge1z - edge2.z * edge1x);
                    normal[2] = edge2.x * edge1y - edge2.y * edge1x;
                    d = normal[0] * pa->x;
                    d += normal[1] * pa->y;
                    d += normal[2] * pa->z;
                    d = -d;
                    if (d + normal[2] * eye->z + normal[1] * eye->y + normal[0] * eye->x > 0.0f) {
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
