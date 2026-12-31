/* 0x10014c20 s3dDefineDMTrack: makes a definition with its own copy of the frames: for each frame, the places of `count` points. A track
   of it starts with the frame `first`, and a frame lasts `interval` milliseconds. 0 only when it needs more than 100 MB at once. */
#include "Dmsprite.h"

DMTrackDefinition* __cdecl s3dDefineDMTrack(T3D_WORLD* world, const char* tag, unsigned int count, unsigned int frames,
                                                     int first, unsigned int interval, T3D_XYZ** list)   /* 0x10014c20 */
{
    DMTrackDefinition* definition;
    DMTrackData* data;
    T3D_XYZ* points = 0;
    T3D_XYZ* start;
    unsigned int i;

    definition = (DMTrackDefinition*)t3dAllocateMemory(sizeof(DMTrackDefinition) + sizeof(DMTrackData));
    if (!definition)
        return 0;
    data = (DMTrackData*)(definition + 1);
    definition->type = 0x49;
    definition->data = data;
    definition->number = 0;
    definition->tag = 0;
    definition->flags = 0;
    definition->shareCount = 0;
    data->numDeformationsPerFrame = count;
    data->numFrames = frames;
    data->frames = 0;
    data->startFrame = first;
    data->updateInterval = interval;
    if (tag) {
        definition->tag = (char*)t3dAllocateMemory(strlen(tag) + 1);
        if (!definition->tag)
            goto failed;
        strcpy(definition->tag, tag);
    }
    if (frames && list) {
        data->frames = (T3D_XYZ**)t3dAllocateMemory(frames * sizeof(T3D_XYZ*));
        if (!data->frames)
            goto failed;
        points = (T3D_XYZ*)t3dAllocateMemory(count * frames * sizeof(T3D_XYZ));
        if (!points)
            goto failed;
        start = points;
        for (i = 0; i < frames; i++) {
            memcpy(points, list[i], count * sizeof(T3D_XYZ));
            data->frames[i] = points;
            points += count;
        }
        points = start;
    }
    if (_t3dAddItemToList(world, definition))
        goto failed;
    if (tag && t3dAddEntryToDictionary(world, definition) < 0) {
        _t3dRemoveItemFromList(world, definition);
        goto failed;
    }
    return definition;

failed:
    if (definition->tag)
        t3dFreeMemory(definition->tag);
    if (data && data->frames)
        t3dFreeMemory(data->frames);
    if (points)
        t3dFreeMemory(points);
    t3dFreeMemory(definition);
    return 0;
}
