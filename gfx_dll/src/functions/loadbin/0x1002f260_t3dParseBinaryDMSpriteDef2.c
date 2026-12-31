/* 0x1002f260 _t3dParseBinaryDMSpriteDef2: fragment type 0x36, the second form of a deformable mesh's definition. If it could not be made,
   the memory of the unpacked texture coordinates would not be freed; that takes a mesh of more than 100 MB. Gives the
   definition from s3dDefineDMSprite2 0x10013470, 0 when that gives none. */
#include <string.h>
#include "WorldFile.h"
#include "RenderFunctions.h"
#include "Volume.h"

typedef struct PackedUV {
    short u;                            /* in 1/256 */
    short v;                            /* 0x02 */
} PackedUV;

typedef struct BinaryDMSpriteDef2 {
    int tag;
    unsigned int flags;                 /* 0x04: 1: center, 2: radius, 0x2000: lightOffset, 0x4000: bounds, 0x8000: the colors have an alpha,
                                           0x10000: t3dgnSpriteDefPolyhedronDataType is its collision volume */
    int materialPalette;                /* 0x08 */
    int track;                          /* 0x0C */
    int rgbTrack;                       /* 0x10 */
    int collisionVolume;                /* 0x14 */
    T3D_XYZ center;                     /* 0x18 */
    T3D_XYZ lightOffset;                /* 0x24: flag 0x2000: where a light bound to the sprite stands (Dmsprite.h); no mesh of the game has it */
    float radius;                       /* 0x30 */
    float bounds[6];                    /* 0x34: flag 0x4000: the bounding box */
    unsigned short numPoints;           /* 0x4C: the lists of these nine follow each other in data */
    unsigned short numUVs;              /* 0x4E */
    unsigned short numNormals;          /* 0x50 */
    unsigned short numColors;           /* 0x52 */
    unsigned short numFaces;            /* 0x54 */
    unsigned short numSkinRuns;         /* 0x56 */
    unsigned short numFaceGroups;       /* 0x58: the face material groups */
    unsigned short numPointGroups;      /* 0x5A: the point material groups */
    unsigned short numDetailSteps;      /* 0x5C */
    unsigned short scale;               /* 0x5E: the points are in 1 / 2^scale */
    char data[1];                       /* 0x60 */
} BinaryDMSpriteDef2;

void* __cdecl t3dAllocateMemory(unsigned int size);                                 /* 0x10081140 */
void __cdecl t3dFreeMemory(void* memory);                                                /* 0x100813a0 */
void* __cdecl s3dAllocateMemoryFromPool(T3D_WORLD* world, unsigned int size, int kind);   /* 0x1001fcf0 */
unsigned int __cdecl s3dCalcDMSpriteDef2AllocSize(const char* tag, unsigned short vertices, unsigned short uvs, unsigned short normals,
    unsigned short colors, unsigned short faces, unsigned short runs, unsigned short faceGroups, unsigned short pointGroups,
    unsigned short steps, int track);   /* 0x100133a0 */
T3D_OBJECT* __cdecl s3dDefineDMSprite2(T3D_WORLD* world, void* memory, const char* tag, unsigned short points, unsigned short uvs,
    unsigned short normals, unsigned short colors, unsigned short faces, unsigned short runs, unsigned short faceGroups,
    unsigned short pointGroups, unsigned short steps, unsigned short scale, void* pointList, T3D_UV* uvList, void* normalList, void* colorList,
    void* faceList, void* runList, void* faceGroupList, void* pointGroupList, void* stepList, void* palette, void* track, void* rgbTrack,
    T3D_XYZ* center, T3D_XYZ* lightOffset, void* volume, float radius, float* bounds);   /* 0x10013470 */
int __cdecl t3dDestroyVolume(T3D_WORLD* world, void* volume);   /* 0x10025070 */

T3D_OBJECT* __cdecl _t3dParseBinaryDMSpriteDef2(T3D_BINARYLOADCONTEXT* file)   /* 0x1002f260 */
{
    BinaryDMSpriteDef2* fragment = (BinaryDMSpriteDef2*)file->fragment;
    char* data;
    void* pointList = 0;
    void* normalList = 0;
    void* colorList = 0;
    void* faceList = 0;
    void* skinRunList = 0;
    void* faceGroupList = 0;
    void* pointGroupList = 0;
    void* detailStepList = 0;
    T3D_UV* uvList = 0;
    PackedUV* from;
    int i;
    void* palette;
    void* track;
    void* rgbTrack;
    void* volume;
    T3D_XYZ center;
    T3D_XYZ lightOffset;
    float radius;
    float* bounds;
    void* memory;
    T3D_OBJECT* definition = 0;

    data = fragment->data;
    if (fragment->numPoints) {
        pointList = data;
        data += fragment->numPoints * 6;           /* x, y, z: shorts */
    }
    if (fragment->numUVs > 0) {
        if (!(file->version & 0x10000000)) {       /* the older form of the file (0x1002ac00): packed */
            uvList = (T3D_UV*)t3dAllocateMemory(fragment->numUVs * sizeof(T3D_UV));
            from = (PackedUV*)data;
            data += fragment->numUVs * sizeof(PackedUV);
            for (i = 0; i < fragment->numUVs; i++) {
                uvList[i].u = from[i].u * 0.00390625f;
                uvList[i].v = from[i].v * 0.00390625f;
            }
        } else {
            uvList = (T3D_UV*)data;
            data += fragment->numUVs * sizeof(T3D_UV);
        }
    }
    if (fragment->numNormals) {
        normalList = data;
        data += fragment->numNormals * 3;          /* x, y, z: chars */
    }
    if (fragment->numColors) {
        colorList = data;
        data += fragment->numColors * 4;
    }
    if (fragment->numFaces) {
        faceList = data;
        data += fragment->numFaces * 8;            /* its flags and three points: shorts */
    }
    if (fragment->numSkinRuns) {
        skinRunList = data;
        data += fragment->numSkinRuns * 4;
    }
    if (fragment->numFaceGroups) {
        faceGroupList = data;
        data += fragment->numFaceGroups * 4;
    }
    if (fragment->numPointGroups) {
        pointGroupList = data;
        data += fragment->numPointGroups * 4;
    }
    if (fragment->numDetailSteps)
        detailStepList = data;
    palette = getReference(file, fragment->materialPalette);
    if (fragment->track)
        track = getReference(file, fragment->track);
    else
        track = 0;
    if (fragment->rgbTrack)
        rgbTrack = getReference(file, fragment->rgbTrack);
    else
        rgbTrack = 0;
    if (fragment->flags & 0x10000)
        volume = &t3dgnSpriteDefPolyhedronDataType;   /* 0x100f9318 */
    else if (fragment->collisionVolume)
        volume = getReference(file, fragment->collisionVolume);
    else
        volume = &t3dgnNullDataType;   /* 0x10a47ed0 */
    if (fragment->flags & 1)
        center = fragment->center;
    else
        memset(&center, 0, sizeof(center));
    if (fragment->flags & 0x2000)
        lightOffset = fragment->lightOffset;
    else
        memset(&lightOffset, 0, sizeof(lightOffset));
    if (fragment->flags & 2)
        radius = fragment->radius;
    else
        radius = 1.0f;
    if (fragment->flags & 0x4000)
        bounds = fragment->bounds;
    else
        bounds = 0;
    memory = s3dAllocateMemoryFromPool(file->world, s3dCalcDMSpriteDef2AllocSize(getFragmentTag(file, fragment->tag), fragment->numPoints,
        fragment->numUVs, fragment->numNormals, fragment->numColors, fragment->numFaces, fragment->numSkinRuns, fragment->numFaceGroups,
        fragment->numPointGroups, fragment->numDetailSteps, track != 0), file->loadFlags);
    if (memory) {
        definition = s3dDefineDMSprite2(file->world, memory, getFragmentTag(file, fragment->tag), fragment->numPoints, fragment->numUVs,
            fragment->numNormals, fragment->numColors, fragment->numFaces, fragment->numSkinRuns, fragment->numFaceGroups,
            fragment->numPointGroups, fragment->numDetailSteps, fragment->scale, pointList, uvList, normalList, colorList, faceList, skinRunList,
            faceGroupList, pointGroupList, detailStepList, palette, track, rgbTrack, &center, &lightOffset, volume, radius, bounds);
        if (!definition)
            t3dDestroyVolume(file->world, volume);
        else {
            if (fragment->flags & 0x8000)
                definition->flags |= 0x200000;
            if (file->loadFlags)
                definition->flags |= 0x10;
            if (!(file->version & 0x10000000) && uvList)
                t3dFreeMemory(uvList);
        }
    }
    return definition;
}
