/* 0x10012da0 s3dDefineDMSprite: makes a mesh definition with its own copies of the lists it is given; 0 only when it needs more than 100
   MB at once. The UVs, point normals and colors are kept only once a device has been made. The box given as `bounds` lasts only without
   points: with points the box is worked out from them (s3dComputeDMSpriteDefBoundingBox 0x100143a0). A material group is given as two
   numbers: how many faces or points it has, and their material. `vertexChains` and `vertexChainList` are not used.
   `offset` is never used and makes no code. The compiler tells only 32 references to one record apart, counted from the end of the function;
   it keeps all earlier ones in their order. The DLL keeps faces ahead of numMeshOps, which takes three references more than the code
   shows. The three parts of the center are the only dwords of the record not named elsewhere; how the original named them is not known. */
#include <stdlib.h>
#include "Dmsprite.h"
#include "T3dglob.h"

S3D_DMSPRITEDEFINITION* __cdecl s3dDefineDMSprite(T3D_WORLD* world, const char* tag, unsigned int points,
                                                       T3D_XYZ* pointList, unsigned int uvs, struct T3D_UV* uvList,
                                                       unsigned int normals, T3D_XYZ* normalList, unsigned int colors,
                                                       unsigned int* colorList, unsigned int vertexChains, void* vertexChainList,
                                                       unsigned int faces, S3D_DMFACE* faceList, struct S3D_MATERIALPALETTE* palette,
                                                       unsigned int runs, DMSkinRun* runList, unsigned int faceGroups,
                                                       short* faceGroupList, unsigned int pointGroups, short* pointGroupList,
                                                       unsigned int steps, S3D_DMSPRITEOP* stepList, struct DMTrack* track,
                                                       struct DMRGBTrack* rgbTrack, T3D_XYZ* center, T3D_XYZ* lightOffset,
                                                       Volume* volume, float radius, float* bounds)   /* 0x10012da0 */
{
    S3D_DMSPRITEDEFINITION* definition;
    DMSpriteData* data;
    short start;
    unsigned int i;
    float offset;

    definition = (S3D_DMSPRITEDEFINITION*)t3dAllocateMemory(sizeof(S3D_DMSPRITEDEFINITION) + sizeof(DMSpriteData));
    if (!definition)
        return 0;
    data = (DMSpriteData*)(definition + 1);
    definition->data = data;
    definition->data2 = 0;
    definition->type = 0x47;
    definition->number = 0;
    definition->tag = 0;
    definition->flags = 0;
    definition->shareCount = 0;
    if (lightOffset)
        definition->flags = 0x800000;
    if (bounds)
        definition->flags |= 0x400000;
    data->numVertices = points;
    data->vertices = 0;
    data->numUVs = uvs;
    data->uvs = 0;
    data->numVertexNormals = normals;
    data->vertexNormals = 0;
    data->numRGBColors = colors;
    data->rgbColors = 0;
    data->numFaces = faces;
    data->materialPalette = palette;
    data->numSkinRuns = runs;
    data->numFaceMaterialGroups = faceGroups;
    data->faces = 0;
    data->numMeshOps = steps;
    data->faceMemory = 0;
    data->planes = 0;
    data->skinRuns = 0;
    data->faceMaterialGroups = 0;
    data->numVertexMaterialGroups = 0;
    data->vertexMaterialGroups = 0;
    data->meshOps = 0;
    data->currentMeshOp = 0;
    data->centerOffset = *center;
    data->vertexUsed = 0;
    data->vertexCacheStamp = 0;
    data->collisionVolume = volume;
    data->boundingRadius = radius;
    data->dmTrack = track;
    data->dmRGBTrack = rgbTrack;
    data->field_A0 = 0;
    data->vertexCache = 0;
    offset = data->centerOffset.x + data->centerOffset.y + data->centerOffset.z;
    if (lightOffset)
        data->lightOffset = *lightOffset;
    else {
        data->lightOffset.x = 0.0f;
        data->lightOffset.y = 0.0f;
        data->lightOffset.z = 0.0f;
    }
    if (bounds)
        memcpy(&data->boundingBoxMin, bounds, 6 * sizeof(float));
    else {
        data->boundingBoxMin.x = 0.0f;
        data->boundingBoxMin.y = 0.0f;
        data->boundingBoxMin.z = 0.0f;
        data->boundingBoxMax.x = 0.0f;
        data->boundingBoxMax.y = 0.0f;
        data->boundingBoxMax.z = 0.0f;
    }
    if (tag) {
        definition->tag = (char*)t3dAllocateMemory(strlen(tag) + 1);
        if (!definition->tag)
            goto failed;
        strcpy(definition->tag, tag);
    }
    if (points > 0) {
        data->vertices = (T3D_XYZ*)t3dAllocateMemory(points * sizeof(T3D_XYZ));
        if (!data->vertices)
            goto failed;
        memcpy(data->vertices, pointList, points * sizeof(T3D_XYZ));
        s3dComputeDMSpriteDefBoundingBox(definition);
    }
    if (_t3dgGlobals.device.type && uvs > 0) {
        data->uvs = t3dAllocateMemory(uvs * 8);
        if (!data->uvs)
            goto failed;
        memcpy(data->uvs, uvList, uvs * 8);
    }
    if (_t3dgGlobals.device.type && normals > 0) {
        data->vertexNormals = t3dAllocateMemory(normals * sizeof(T3D_XYZ));
        if (!data->vertexNormals)
            goto failed;
        memcpy(data->vertexNormals, normalList, normals * sizeof(T3D_XYZ));
    }
    if (_t3dgGlobals.device.type && colors > 0) {
        data->rgbColors = (unsigned int*)t3dAllocateMemory(colors * sizeof(unsigned int));
        if (!data->rgbColors)
            goto failed;
        memcpy(data->rgbColors, colorList, colors * sizeof(unsigned int));
    }
    if (faces > 0) {
        data->faceMemory = t3dAllocateMemory((faces + 2) * sizeof(S3D_DMFACE));
        if (!data->faceMemory)
            goto failed;
        data->faces = (S3D_DMFACE*)(((unsigned int)data->faceMemory + 32) & ~31);
        memcpy(data->faces, faceList, faces * sizeof(S3D_DMFACE));
    }
    if (runs > 0) {
        data->skinRuns = (DMSkinRun*)t3dAllocateMemory(runs * sizeof(DMSkinRun));
        if (!data->skinRuns)
            goto failed;
        memcpy(data->skinRuns, runList, runs * sizeof(DMSkinRun));
    }
    if (faceGroups > 0) {
        data->faceMaterialGroups = (DMMaterialGroup*)t3dAllocateMemory(faceGroups * sizeof(DMMaterialGroup));
        if (!data->faceMaterialGroups)
            goto failed;
        start = 0;
        for (i = 0; i < faceGroups; i++) {
            data->faceMaterialGroups[i].first = start;
            data->faceMaterialGroups[i].count = faceGroupList[i * 2];
            data->faceMaterialGroups[i].material = faceGroupList[i * 2 + 1];
            start += faceGroupList[i * 2];
        }
        qsort(data->faceMaterialGroups, faceGroups, sizeof(DMMaterialGroup), s3dFaceMaterialGroupCompare);
    }
    if (pointGroups > 0) {
        data->vertexMaterialGroups = (DMVertexMaterialGroup*)t3dAllocateMemory(pointGroups * sizeof(DMVertexMaterialGroup));
        if (!data->vertexMaterialGroups)
            goto failed;
        start = 0;
        for (i = 0; i < pointGroups; i++) {
            data->vertexMaterialGroups[i].group.first = start;
            data->vertexMaterialGroups[i].field_06 = 0;
            data->vertexMaterialGroups[i].group.material = pointGroupList[1];
            data->vertexMaterialGroups[i].group.count = pointGroupList[0];
            start += pointGroupList[0];
            pointGroupList += 2;
        }
        data->numVertexMaterialGroups = pointGroups;
        qsort(data->vertexMaterialGroups, pointGroups, sizeof(DMVertexMaterialGroup), s3dFaceMaterialGroupCompare);
    }
    if (steps > 0) {
        data->meshOps = (S3D_DMSPRITEOP*)t3dAllocateMemory(steps * sizeof(S3D_DMSPRITEOP));
        if (!data->meshOps)
            goto failed;
        memcpy(data->meshOps, stepList, steps * sizeof(S3D_DMSPRITEOP));
    }
    if (s3dCreateDMSpriteVertexActiveArray(definition))
        goto failed;
    if (_t3dAddItemToList(world, definition))
        goto failed;
    if (tag && t3dAddEntryToDictionary(world, definition) < 0) {
        _t3dRemoveItemFromList(world, definition);
        goto failed;
    }
    if (track)
        t3dShareObject(track);
    if (rgbTrack)
        t3dShareObject(rgbTrack);
    if (palette)
        t3dShareObject(palette);
    return definition;
failed:
    if (definition->tag)
        t3dFreeMemory(definition->tag);
    if (data) {
        if (data->vertices)
            t3dFreeMemory(data->vertices);
        if (data->uvs)
            t3dFreeMemory(data->uvs);
        if (data->vertexNormals)
            t3dFreeMemory(data->vertexNormals);
        if (data->rgbColors)
            t3dFreeMemory(data->rgbColors);
        if (data->faceMemory)
            t3dFreeMemory(data->faceMemory);
        if (data->planes)
            t3dFreeMemory(data->planes);
        if (data->skinRuns)
            t3dFreeMemory(data->skinRuns);
        if (data->faceMaterialGroups)
            t3dFreeMemory(data->faceMaterialGroups);
        if (data->vertexMaterialGroups)
            t3dFreeMemory(data->vertexMaterialGroups);
        if (data->meshOps)
            t3dFreeMemory(data->meshOps);
        if (data->vertexUsed)
            t3dFreeMemory(data->vertexUsed);
    }
    t3dFreeMemory(definition);
    return 0;
}
