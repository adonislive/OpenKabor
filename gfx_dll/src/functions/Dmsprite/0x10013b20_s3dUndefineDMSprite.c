/* 0x10013b20 s3dUndefineDMSprite: frees a mesh definition nothing uses, its collision volume, and its palette and tracks when nothing
   else uses them; memory that the caller gave (flag 0x20) is not freed. Gives 0, or -49852 while the definition is still used. */
#include "Dmsprite.h"

/* as s3dDestroyDMRGBTrack 0x10015580, which the DLL exports as s3dDestroyDMTrack too */
static __inline int destroyTrack(T3D_WORLD* world, DMRGBTrack* track)
{
    int result;

    if (track->shareCount)
        return -49858;
    t3dUnshareObject(track->definition);
    if (track->flags & 1)
        t3dRemoveEntryFromDictionary(world, track->tag);
    result = _t3dRemoveItemFromList(world, track);
    if (track->tag)
        t3dFreeMemory(track->tag);
    t3dFreeMemory(track);
    return result;
}

int __cdecl s3dUndefineDMSprite(T3D_WORLD* world, S3D_DMSPRITEDEFINITION* definition)   /* 0x10013b20 */
{
    DMSpriteData* data;
    DMSpriteData2* data2;
    int result;

    if (definition->shareCount) {
        result = -49852;
        goto done;
    }
    data = definition->data;
    if (data) {
        if (data->collisionVolume)
            t3dDestroyVolume(world, data->collisionVolume);
        if (data->dmTrack) {
            t3dUnshareObject(data->dmTrack);
            if (!t3dGetObjectNumShares(data->dmTrack))
                destroyTrack(world, (DMRGBTrack*)data->dmTrack);
        }
        if (data->dmRGBTrack) {
            t3dUnshareObject(data->dmRGBTrack);
            if (!t3dGetObjectNumShares(data->dmRGBTrack))
                destroyTrack(world, data->dmRGBTrack);
        }
        if (data->materialPalette) {
            t3dUnshareObject(data->materialPalette);
            if (!t3dGetObjectNumShares(data->materialPalette))
                s3dDestroyMaterialPalette(world, data->materialPalette);
        }
        if (data->vertices)
            t3dFreeMemory(data->vertices);
        if (data->uvs)
            t3dFreeMemory(data->uvs);
        if (data->vertexNormals)
            t3dFreeMemory(data->vertexNormals);
        if (data->rgbColors)
            t3dFreeMemory(data->rgbColors);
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
        if (data->faceMemory)
            t3dFreeMemory(data->faceMemory);
        if (data->planes)
            t3dFreeMemory(data->planes);
        if (data->vertexCache)
            t3dFreeMemory(data->vertexCache);
    } else {
        data2 = definition->data2;
        if (data2->collisionVolume)
            t3dDestroyVolume(world, data2->collisionVolume);
        if (data2->dmTrack) {
            t3dUnshareObject(data2->dmTrack);
            if (!t3dGetObjectNumShares(data2->dmTrack))
                destroyTrack(world, (DMRGBTrack*)data2->dmTrack);
        }
        if (data2->dmRGBTrack) {
            t3dUnshareObject(data2->dmRGBTrack);
            if (!t3dGetObjectNumShares(data2->dmRGBTrack))
                destroyTrack(world, data2->dmRGBTrack);
        }
        if (data2->materialPalette) {
            t3dUnshareObject(data2->materialPalette);
            if (!t3dGetObjectNumShares(data2->materialPalette))
                s3dDestroyMaterialPalette(world, data2->materialPalette);
        }
    }
    if (definition->flags & 1)
        t3dRemoveEntryFromDictionary(world, definition->tag);
    result = _t3dRemoveItemFromList(world, definition);
    if (definition->tag && !definition->data2)
        t3dFreeMemory(definition->tag);
    if (!(definition->flags & 0x20))
        t3dFreeMemory(definition);
done:
    return result;
}
