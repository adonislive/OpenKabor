/* 0x100498d0 s3dBackFaceCullDMSpriteInObjectSpaceWithTrack2 (named as in the Mac and PPC clients, processDynamicMeshBackfaceCulling
   here before): as s3dBackFaceCullDMSpriteInEyeSpace2 0x10050060, for a DM sprite whose definition was made by s3dDefineDMSprite2 and
   whose points are the current frame of its DM track (s3dDefineDMTrack2's packed points, 3 shorts each, times the definition's scale
   _t3dgGlobals.pointScale[scale]): which of its faces are seen from the point eye (in the sprite's own space) (faceSides: 1 from the
   front, 2 from behind) and which points they use (pointsInView: 1), material group by material group. A face left out at this detail
   (flag 1) is not seen; under a one-sided material a face is seen when eye is in front of its plane, under a two-sided one always.
   Gives 1. The copies of the first corner's x, y and z before their products are needed for the DLL's order of work. */
// COMPILE_FLAGS: /O2
#include <string.h>
#include "PaintDMs.h"
extern "C" {
#include "Dmsprite.h"
#include "Materapi.h"
}

typedef struct DMPackedPoint {     /* a point of a frame of s3dDefineDMTrack2 */
    short x, y, z;
} DMPackedPoint;

extern "C" int s3dBackFaceCullDMSpriteInObjectSpaceWithTrack2(S3D_DMSPRITEINSTANCE* sprite, T3D_XYZ* eye, T3D_RENDERCONTEXT* context)
{
    MaterialDefinition** materials;
    S3D_DMSPRITEDEFINITION* definition;
    DMTrack* track;
    DMMaterialRun* group;
    DMMaterialRun* groupEnd;
    S3D_DMFACE2* face;
    DMPackedPoint* points;
    DMPackedPoint* pa;
    DMPackedPoint* pb;
    DMPackedPoint* pc;
    unsigned char* inView;
    unsigned char* faceSide;
    float scale;
    float x0, y0, z0, x1, y1, z1;
    T3D_XYZ edge1;
    float edge2x, edge2y, edge2z;
    float normal[3];
    float d;
    float px, py, pz;
    unsigned int n;
    unsigned int a;
    unsigned int b;
    unsigned int c;

    definition = sprite->definition;
    materials = sprite->materialPalette->entries;
    scale = _t3dgGlobals.pointScale[definition->data2->scale];
    inView = context->pointsInView;
    track = sprite->dmTrack;
    points = (DMPackedPoint*)track->definition->data2->frames + track->timing.currentFrame * track->definition->data2->numDeformationsPerFrame;
    face = definition->data2->faces;
    group = definition->data2->faceMaterialGroups;
    groupEnd = group + definition->data2->numFaceMaterialGroups;
    faceSide = context->faceSides;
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
                    pa = &points[a];
                    pb = &points[b];
                    pc = &points[c];
                    x1 = pb->x * scale;
                    x0 = pa->x * scale;
                    edge1.x = x1 - x0;
                    y1 = pb->y * scale;
                    y0 = pa->y * scale;
                    edge1.y = y1 - y0;
                    z1 = pb->z * scale;
                    z0 = pa->z * scale;
                    edge1.z = z1 - z0;
                    edge2x = pc->x * scale - x1;
                    edge2y = pc->y * scale - y1;
                    edge2z = pc->z * scale - z1;
                    normal[0] = edge2y * edge1.z - edge2z * edge1.y;
                    normal[1] = -(edge2x * edge1.z - edge2z * edge1.x);
                    normal[2] = edge2x * edge1.y - edge2y * edge1.x;
                    pz = z0;
                    d = normal[2] * pz;
                    py = y0;
                    d += normal[1] * py;
                    px = x0;
                    d += normal[0] * px;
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
                    x1 = pb->x * scale;
                    x0 = pa->x * scale;
                    edge1.x = x1 - x0;
                    y1 = pb->y * scale;
                    y0 = pa->y * scale;
                    edge1.y = y1 - y0;
                    z1 = pb->z * scale;
                    z0 = pa->z * scale;
                    edge1.z = z1 - z0;
                    edge2x = pc->x * scale - x1;
                    edge2y = pc->y * scale - y1;
                    edge2z = pc->z * scale - z1;
                    normal[0] = edge2y * edge1.z - edge2z * edge1.y;
                    normal[1] = -(edge2x * edge1.z - edge2z * edge1.x);
                    normal[2] = edge2x * edge1.y - edge2y * edge1.x;
                    pz = z0;
                    d = normal[2] * pz;
                    py = y0;
                    d += normal[1] * py;
                    px = x0;
                    d += normal[0] * px;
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
