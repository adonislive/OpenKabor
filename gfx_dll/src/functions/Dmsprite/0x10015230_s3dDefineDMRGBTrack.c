/* 0x10015230 s3dDefineDMRGBTrack: makes a definition with its own copy of the frames: for each frame, `count` colors. A track of it
   starts with the frame `first`, and a frame lasts `interval` milliseconds. 0 only when it needs more than 100 MB at once. */
#include "Dmsprite.h"

DMRGBTrackDefinition* __cdecl s3dDefineDMRGBTrack(T3D_WORLD* world, const char* tag, unsigned int count, unsigned int frames,
                                                           int first, unsigned int interval, unsigned int** list)   /* 0x10015230 */
{
    DMRGBTrackDefinition* definition;
    unsigned int* colors = 0;
    unsigned int* start;
    unsigned int i;

    definition = (DMRGBTrackDefinition*)t3dAllocateMemory(sizeof(DMRGBTrackDefinition));
    if (!definition)
        return 0;
    definition->type = 0x4e;
    definition->number = 0;
    definition->tag = 0;
    definition->flags = 0;
    definition->shareCount = 0;
    definition->numFrames = frames;
    definition->frames = 0;
    definition->numDeformationsPerFrame = count;
    definition->startFrame = first;
    definition->updateInterval = interval;
    if (tag) {
        definition->tag = (char*)t3dAllocateMemory(strlen(tag) + 1);
        if (!definition->tag)
            goto failed;
        strcpy(definition->tag, tag);
    }
    if (frames && list) {
        definition->frames = (unsigned int**)t3dAllocateMemory(frames * sizeof(unsigned int*));
        if (!definition->frames)
            goto failed;
        colors = (unsigned int*)t3dAllocateMemory(count * frames * sizeof(unsigned int));
        if (!colors)
            goto failed;
        start = colors;
        for (i = 0; i < frames; i++) {
            memcpy(colors, list[i], count * sizeof(unsigned int));
            definition->frames[i] = colors;
            colors += count;
        }
        colors = start;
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
    if (definition->frames)
        t3dFreeMemory(definition->frames);
    if (colors)
        t3dFreeMemory(colors);
    t3dFreeMemory(definition);
    return 0;
}
