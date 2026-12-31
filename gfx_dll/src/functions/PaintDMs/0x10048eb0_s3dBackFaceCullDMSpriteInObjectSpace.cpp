/* 0x10048eb0 s3dBackFaceCullDMSpriteInObjectSpace (named as in the Mac and PPC clients, processMeshFacesVisibility_10048eb0 here
   before): as s3dBackFaceCullDMSpriteInObjectSpace2 0x100490a0, for a DM sprite whose definition was made by s3dDefineDMSprite: which of its
   faces are seen from the point eye (in the sprite's own space) (faceSides: 1 from the front, 2 from behind) and which points they use
   (pointsInView: 1), material group by material group. A face left out at this detail (flag 1) is not seen; under a one-sided material a face is seen
   when eye is in front of its plane (the definition's planes), under a two-sided one always. Gives 1.
   eye's x is copied to ex just before each plane test: the copy makes the DLL load eye.x first in the x product (fld eye;
   fmul plane), where the plain eye->x loads the plane first, as in s3dBackFaceCullDMSpriteInObjectSpace2 (4 bytes); operand orders, term orders,
   pointer types and no-code (float) casts did not. */
// COMPILE_FLAGS: /O2
#include <string.h>
#include "PaintDMs.h"
extern "C" {
#include "Dmsprite.h"
#include "Materapi.h"
}

extern "C" int s3dBackFaceCullDMSpriteInObjectSpace(S3D_DMSPRITEINSTANCE* sprite, T3D_XYZ* eye, T3D_RENDERCONTEXT* context)
{
    S3D_DMSPRITEDEFINITION* definition;
    MaterialDefinition** materials;
    unsigned char* inView;
    unsigned char* faceSide;
    DMMaterialGroup* group;
    DMMaterialGroup* groupEnd;
    S3D_DMFACE* face;
    S3D_PLANE* plane;
    unsigned int n;
    unsigned int a;
    unsigned int b;
    unsigned int c;
    float ex;

    definition = sprite->definition;
    materials = sprite->materialPalette->entries;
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
        plane = definition->data->planes + group->first;
        if (!materials[group->material]->twoSided) {
            for (; n; n--) {
                if (!(face->flags & 1)) {
                    a = face->vertices[0];
                    b = face->vertices[1];
                    c = face->vertices[2];
                    ex = eye->x;
                    if (plane->normal.z * eye->z + plane->normal.y * eye->y + plane->normal.x * ex + plane->distance > 0.0f) {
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
                    ex = eye->x;
                    if (plane->normal.z * eye->z + plane->normal.y * eye->y + plane->normal.x * ex + plane->distance > 0.0f) {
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
