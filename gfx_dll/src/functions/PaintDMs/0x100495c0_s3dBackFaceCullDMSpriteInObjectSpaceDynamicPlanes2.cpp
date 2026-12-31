/* 0x100495c0 s3dBackFaceCullDMSpriteInObjectSpaceDynamicPlanes2 (named as in the Mac and PPC clients,
   processMeshBackfaceCulling_100495c0 here before): as s3dBackFaceCullDMSpriteInEyeSpace2 0x10050060, for a DM sprite whose definition
   was made by s3dDefineDMSprite2, with the definition's own points (vertices) and the point eye (in the sprite's own space): which of
   its faces are seen from eye (faceSides: 1 from the front, 2 from behind) and which points they use (pointsInView: 1), material group
   by material group. A face left out at this detail (flag 1) is not seen; under a one-sided material a face is seen when eye is in
   front of its plane, under a two-sided one always. Gives 1. The group end set between the two context reads, the y and z of the first
   edge as a load and a subtract, and the copies of the first corner's z and y before their products are needed for the DLL's order of
   work. */
// COMPILE_FLAGS: /O2
#include <string.h>
#include "PaintDMs.h"
extern "C" {
#include "Dmsprite.h"
#include "Materapi.h"
}

extern "C" int s3dBackFaceCullDMSpriteInObjectSpaceDynamicPlanes2(S3D_DMSPRITEINSTANCE* sprite, T3D_XYZ* eye, T3D_RENDERCONTEXT* context)
{
    S3D_DMSPRITEDEFINITION* definition;
    MaterialDefinition** materials;
    DMMaterialRun* group;
    DMMaterialRun* groupEnd;
    S3D_DMFACE2* face;
    S3D_PVERTEX2* points;
    unsigned char* inView;
    unsigned char* faceSide;
    T3D_XYZ* pa;
    T3D_XYZ* pb;
    T3D_XYZ* pc;
    float edge1x, edge1y, edge1z;
    T3D_XYZ edge2;
    T3D_XYZ normal;
    float d;
    float py, pz;
    unsigned int n;
    unsigned int a;
    unsigned int b;
    unsigned int c;

    definition = sprite->definition;
    materials = sprite->materialPalette->entries;
    points = definition->data2->vertices;
    group = definition->data2->faceMaterialGroups;
    inView = context->pointsInView;
    groupEnd = group + definition->data2->numFaceMaterialGroups;
    faceSide = context->faceSides;
    face = definition->data2->faces;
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
                    pa = &points[a].position;
                    pb = &points[b].position;
                    edge1x = pb->x - pa->x;
                    edge1y = pb->y;
                    edge1y -= pa->y;
                    edge1z = pb->z;
                    edge1z -= pa->z;
                    pc = &points[c].position;
                    edge2.x = pc->x - pb->x;
                    edge2.y = pc->y - pb->y;
                    edge2.z = pc->z - pb->z;
                    normal.x = edge2.y * edge1z - edge2.z * edge1y;
                    normal.y = -(edge2.x * edge1z - edge2.z * edge1x);
                    normal.z = edge2.x * edge1y - edge2.y * edge1x;
                    pz = pa->z;
                    d = normal.z * pz;
                    py = pa->y;
                    d += normal.y * py;
                    d += normal.x * pa->x;
                    d = -d;
                    if (d + normal.z * eye->z + normal.y * eye->y + normal.x * eye->x > 0.0f) {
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
                    pa = &points[a].position;
                    pb = &points[b].position;
                    edge1x = pb->x - pa->x;
                    edge1y = pb->y;
                    edge1y -= pa->y;
                    edge1z = pb->z;
                    edge1z -= pa->z;
                    pc = &points[c].position;
                    edge2.x = pc->x - pb->x;
                    edge2.y = pc->y - pb->y;
                    edge2.z = pc->z - pb->z;
                    normal.x = edge2.y * edge1z - edge2.z * edge1y;
                    normal.y = -(edge2.x * edge1z - edge2.z * edge1x);
                    normal.z = edge2.x * edge1y - edge2.y * edge1x;
                    pz = pa->z;
                    d = normal.z * pz;
                    py = pa->y;
                    d += normal.y * py;
                    d += normal.x * pa->x;
                    d = -d;
                    if (d + normal.z * eye->z + normal.y * eye->y + normal.x * eye->x > 0.0f) {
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
