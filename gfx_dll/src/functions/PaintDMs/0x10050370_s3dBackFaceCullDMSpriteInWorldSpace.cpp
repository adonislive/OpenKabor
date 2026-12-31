/* 0x10050370 s3dBackFaceCullDMSpriteInWorldSpace (named as in the Mac and PPC clients, processMeshFacesForRendering_10050370 here
   before): as s3dBackFaceCullWorldDMSprite2 0x10050580, for a DM sprite whose definition was made by s3dDefineDMSprite: which of its
   faces are seen (the render context's faceSides: 1 from the front, 2 from behind) and which points they use (pointsInView: 1),
   material group by material group; a face left out at this detail is not seen; under a one-sided material a face is seen when the
   camera (minus the context's minusCameraX, Y, Z) is in front of its plane, under a two-sided one always. Gives 1. The registers need
   definition set before materials, faceSide itself set before the loop, and the lines n, face, faceSide, plane in this order. */
// COMPILE_FLAGS: /O2
#include <string.h>
#include "PaintDMs.h"
extern "C" {
#include "Dmsprite.h"
#include "Materapi.h"
}

extern "C" int s3dBackFaceCullDMSpriteInWorldSpace(S3D_DMSPRITEINSTANCE* sprite, T3D_RENDERCONTEXT* context)
{
    S3D_DMSPRITEDEFINITION* definition;
    MaterialDefinition** materials;
    unsigned char* inView;
    DMMaterialGroup* group;
    DMMaterialGroup* groupEnd;
    unsigned char* faceSide;
    S3D_DMFACE* face;
    S3D_PLANE* plane;
    float x;
    float y;
    float z;
    unsigned int n;
    unsigned int a;
    unsigned int b;
    unsigned int c;

    definition = sprite->definition;
    materials = sprite->materialPalette->entries;
    faceSide = context->faceSides;
    inView = context->pointsInView;
    group = definition->data->faceMaterialGroups;
    groupEnd = group + definition->data->numFaceMaterialGroups;
    memset(inView, 0, definition->data->numVertices);
    memset(faceSide, 0, definition->data->numFaces);
    x = -context->minusCameraX;
    y = -context->minusCameraY;
    z = -context->minusCameraZ;
    for (; group < groupEnd; group++) {
        n = group->count;
        face = definition->data->faces + group->first;
        faceSide = context->faceSides + group->first;
        plane = definition->data->planes + group->first;
        if (!materials[group->material]->twoSided) {
            for (; n; n--) {
                if (!(face->flags & 1)) {
                    a = face->vertices[0];
                    b = face->vertices[1];
                    c = face->vertices[2];
                    if (z * plane->normal.z + y * plane->normal.y + x * plane->normal.x + plane->distance > 0.0f) {
                        *faceSide = 1;
                        inView[a] = 1;
                        inView[b] = 1;
                        inView[c] = 1;
                    }
                }
                faceSide++;
                face++;
                plane++;
            }
        } else {
            for (; n; n--) {
                if (!(face->flags & 1)) {
                    a = face->vertices[0];
                    b = face->vertices[1];
                    c = face->vertices[2];
                    if (z * plane->normal.z + y * plane->normal.y + x * plane->normal.x + plane->distance > 0.0f) {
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
                plane++;
            }
        }
    }
    return 1;
}
