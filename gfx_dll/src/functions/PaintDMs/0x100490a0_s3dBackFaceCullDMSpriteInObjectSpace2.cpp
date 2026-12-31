/* 0x100490a0 s3dBackFaceCullDMSpriteInObjectSpace2 (named as in the Mac and PPC clients, processMeshBackfaceCulling_100490a0 here
   before): as s3dBackFaceCullWorldDMSprite2 0x10050580, for a DM sprite whose definition was made by s3dDefineDMSprite2, with the point eye
   (in the sprite's own space): which of its faces are seen from eye (faceSides: 1 from the front, 2 from behind) and which points they use
   (pointsInView: 1), material group by material group. A face left out at this detail (flag 1) is not seen; under a one-sided material a face
   is seen when eye is in front of its plane (the definition's planes), under a two-sided one always. Gives 1. */
// COMPILE_FLAGS: /O2
#include <string.h>
#include "PaintDMs.h"
extern "C" {
#include "Dmsprite.h"
#include "Materapi.h"
}

extern "C" int s3dBackFaceCullDMSpriteInObjectSpace2(S3D_DMSPRITEINSTANCE* sprite, T3D_XYZ* eye, T3D_RENDERCONTEXT* context)
{
    S3D_DMSPRITEDEFINITION* definition;
    MaterialDefinition** materials;
    unsigned char* inView;
    unsigned char* faceSide;
    DMMaterialRun* group;
    DMMaterialRun* groupEnd;
    S3D_DMFACE2* face;
    S3D_PLANE* plane;
    unsigned int n;
    unsigned int a;
    unsigned int b;
    unsigned int c;

    definition = sprite->definition;
    materials = sprite->materialPalette->entries;
    inView = context->pointsInView;
    faceSide = context->faceSides;
    group = definition->data2->faceMaterialGroups;
    groupEnd = group + definition->data2->numFaceMaterialGroups;
    face = definition->data2->faces;
    plane = definition->data2->planes;
    memset(inView, 0, definition->data2->numVertices);
    memset(faceSide, 0, definition->data2->numFaces);
    for (; group < groupEnd; group++) {
        n = group->count;
        if (!materials[group->material]->twoSided) {
            for (; n; n--) {
                if (!(face->flags & 1)) {
                    a = face->vertices[0];
                    b = face->vertices[1];
                    c = face->vertices[2];
                    if (plane->normal.z * eye->z + plane->normal.y * eye->y + plane->normal.x * eye->x + plane->distance > 0.0f) {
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
                    if (plane->normal.z * eye->z + plane->normal.y * eye->y + plane->normal.x * eye->x + plane->distance > 0.0f) {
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
