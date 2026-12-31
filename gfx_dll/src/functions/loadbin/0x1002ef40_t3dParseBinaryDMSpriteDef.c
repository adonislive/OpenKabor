/* 0x1002ef40 _t3dParseBinaryDMSpriteDef: fragment type 0x2C, a deformable mesh's definition; the name is the one in its error
   message. Gives the definition from s3dDefineDMSprite 0x10012da0, 0 when that gives none. */
#include <string.h>
#include "WorldFile.h"
#include "Dmsprite.h"

typedef struct BinaryDMSpriteDef {
    int tag;
    unsigned int flags;                 /* 0x04: 1: center, 2: radius, 0x400, 0x800, 0x1000, 0x2000, 0x4000: what else is in data; 0x8000: the
                                           colors have an alpha */
    unsigned int numPoints;             /* 0x08: the lists of these seven follow each other in data */
    unsigned int numUVs;                /* 0x0C */
    unsigned int numNormals;            /* 0x10 */
    unsigned int numVertexChains;       /* 0x14: the parser's word; s3dDefineDMSprite doesn't use them */
    unsigned int numFaces;              /* 0x18 */
    unsigned int numDetailSteps;        /* 0x1C */
    unsigned int numSkinRuns;           /* 0x20 */
    int materialPalette;                /* 0x24 */
    int track;                          /* 0x28 */
    int rgbTrack;                       /* 0x2C: by its place, as in the second form (0x1002f260); not used here, and 0 in the game's files */
    int collisionVolume;                /* 0x30 */
    T3D_XYZ center;                     /* 0x34 */
    float radius;                       /* 0x40 */
    int data[1];                        /* 0x44: the seven lists; 0x400: colors, 0x800: face material groups, 0x1000: point material groups, each
                                           with its length before it; 0x2000: lightOffset, 0x4000: the bounding box */
} BinaryDMSpriteDef;

extern int t3dgn_NumObseleteObjects;                /* objects in the older forms of the files, for s3dGetNumObsoleteObjects 0x10030170 */   /* 0x102089c8 */

S3D_DMSPRITEDEFINITION* __cdecl s3dDefineDMSprite(T3D_WORLD* world, const char* tag, unsigned int points, int* pointList, unsigned int uvs,
    int* uvList, unsigned int normals, int* normalList, unsigned int colors, int* colorList, unsigned int vertexChains, int* vertexChainList,
    unsigned int faces, int* faceList, void* palette, unsigned int runs, int* runList, unsigned int faceGroups, int* faceGroupList,
    unsigned int pointGroups, int* pointGroupList, unsigned int steps, int* stepList, void* track, void* rgbTrack, T3D_XYZ* center,
    T3D_XYZ* lightOffset, void* volume, float radius, int* bounds);   /* 0x10012da0 */
int __cdecl ftxtdebug(const char* format, ...);   /* 0x10010d70 */

S3D_DMSPRITEDEFINITION* __cdecl _t3dParseBinaryDMSpriteDef(T3D_BINARYLOADCONTEXT* file)   /* 0x1002ef40 */
{
    BinaryDMSpriteDef* fragment = (BinaryDMSpriteDef*)file->fragment;
    int* data = fragment->data;
    unsigned int numColors = 0;
    int* colorList = 0;
    unsigned int numFaceGroups = 0;
    int* faceGroupList = 0;
    unsigned int numPointGroups = 0;
    int* pointGroupList = 0;
    int* pointList;
    int* uvList;
    int* normalList;
    int* vertexChainList;
    int* faceList;
    int* detailStepList;
    int* skinRunList;
    int* bounds;
    void* palette;
    void* track;
    void* volume;
    T3D_XYZ center;
    T3D_XYZ lightOffset;
    float radius;
    S3D_DMSPRITEDEFINITION* definition;

    pointList = data;
    data += fragment->numPoints * 3;
    uvList = data;
    data += fragment->numUVs * 2;
    normalList = data;
    data += fragment->numNormals * 3;
    vertexChainList = data;
    data += fragment->numVertexChains;
    faceList = data;
    data += fragment->numFaces * 4;
    detailStepList = data;
    data += fragment->numDetailSteps * 3;
    skinRunList = data;
    data += fragment->numSkinRuns;
    if (fragment->flags & 0x400) {
        numColors = *data++;
        if (numColors > 0) {
            colorList = data;
            data += numColors;
        }
    }
    if (fragment->flags & 0x800) {
        numFaceGroups = *data++;
        if (numFaceGroups > 0) {
            faceGroupList = data;
            data += numFaceGroups;
        }
    }
    if (fragment->flags & 0x1000) {
        numPointGroups = *data++;
        if (numPointGroups > 0) {
            pointGroupList = data;
            data += numPointGroups;
        }
    }
    palette = getReference(file, fragment->materialPalette);
    if (fragment->track)
        track = getReference(file, fragment->track);
    else
        track = 0;
    if (fragment->collisionVolume)
        volume = getReference(file, fragment->collisionVolume);
    else
        volume = &t3dgnNullDataType;   /* 0x10a47ed0 */
    if (fragment->flags & 1)
        center = fragment->center;
    else
        memset(&center, 0, sizeof(center));
    if (fragment->flags & 2)
        radius = fragment->radius;
    else
        radius = 1.0f;
    if (fragment->flags & 0x2000) {
        lightOffset = *(T3D_XYZ*)data;
        data += 3;
    } else
        memset(&lightOffset, 0, sizeof(lightOffset));
    if (fragment->flags & 0x4000)
        bounds = data;
    else
        bounds = 0;
    definition = s3dDefineDMSprite(file->world, getFragmentTag(file, fragment->tag), fragment->numPoints, pointList, fragment->numUVs, uvList,
        fragment->numNormals, normalList, numColors, colorList, fragment->numVertexChains, vertexChainList, fragment->numFaces, faceList,
        palette, fragment->numSkinRuns, skinRunList, numFaceGroups, faceGroupList, numPointGroups, pointGroupList, fragment->numDetailSteps,
        detailStepList, track, 0, &center, &lightOffset, volume, radius, bounds);
    if (!definition)
        t3dDestroyVolume(file->world, volume);
    else {
        if (fragment->flags & 0x8000)
            definition->flags |= 0x200000;
        if (definition->data && (!definition->data->vertexMaterialGroups || !definition->data->faceMaterialGroups) && definition->data->numVertices)
            ftxtdebug("_t3dParseBinaryDMSpriteDef: DMSprite \"%s\" needs to be re-exported and/or .t3d file re-built.\n", definition->tag);
        if (!track && !fragment->numSkinRuns)
            s3dComputeDMSpriteDefPlanarEquations(definition, 1);
        t3dgn_NumObseleteObjects++;
        if (file->loadFlags)
            definition->flags |= 0x10;
    }
    return definition;
}
