/* 0x10050580 s3dBackFaceCullWorldDMSprite2 (named as in the Mac and PPC clients, processMeshTriangleVisibility here before): for a DM
   sprite definition made by s3dDefineDMSprite2, which of its faces are seen (the render context's faceSides: 1 from the front, 2 from
   behind) and which points they use (pointsInView: 1), material group by material group: a face left out at this detail is not seen;
   under a one-sided material a face is seen when the camera is in front of its plane, under a two-sided one always. The camera's place
   (minus the context's minusCameraX, Y, Z) is taken less the definition's center offset, as its points and planes are. Gives 1. */
// COMPILE_FLAGS: /O2
#include <string.h>
#include "PaintDMs.h"
extern "C" {
#include "Dmsprite.h"
#include "Materapi.h"
}

extern "C" int s3dBackFaceCullWorldDMSprite2(S3D_DMSPRITEDEFINITION* mesh, S3D_MATERIALPALETTE* palette, T3D_RENDERCONTEXT* context)
{
    MaterialDefinition** materials;
    unsigned char* faceSide;
    unsigned char* inView;
    DMMaterialRun* group;
    DMMaterialRun* groupEnd;
    DMSpriteData2* data;
    S3D_DMFACE2* face;
    S3D_PLANE* plane;
    float x;
    float y;
    float z;
    unsigned int n;
    unsigned int a;
    unsigned int b;
    unsigned int c;

    materials = palette->entries;
    inView = context->pointsInView;
    faceSide = context->faceSides;
    data = mesh->data2;
    x = -context->minusCameraX - data->centerOffset.x;
    group = data->faceMaterialGroups;
    groupEnd = group + data->numFaceMaterialGroups;
    face = data->faces;
    y = -context->minusCameraY - data->centerOffset.y;
    plane = data->planes;
    z = -context->minusCameraZ - data->centerOffset.z;
    memset(inView, 0, data->numVertices);
    memset(faceSide, 0, mesh->data2->numFaces);
    for (; group < groupEnd; group++) {
        n = group->count;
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
