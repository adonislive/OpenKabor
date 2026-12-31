/* 0x10014e30 s3dDefineDMTrack2: makes a definition, its tag and a copy of the frames in one piece of memory (the one given, or a new
   one): for each frame, three shorts for each of `count` points. A track of it starts with the frame `first`, and a frame lasts
   `interval` milliseconds. `scale` is only kept: the points are drawn with the scale of their mesh. 0 only when it needs more than 100 MB
   at once. The DLL's own mistake: it does not set `data`, by which the other functions tell the two kinds of definition apart
   (s3dDefineDMSprite2 0x10013470 sets it to 0). Memory that the caller gives must have 0 there. */
#include "Dmsprite.h"

/* as s3dCalcDMTrackDef2AllocSize 0x10014df0 */
static __inline unsigned int getTrackSize(const char* tag, unsigned short count, unsigned short frames)
{
    unsigned int size = count * frames * 6 + sizeof(DMTrackDefinition) + sizeof(DMTrackData2);

    if (tag)
        size += strlen(tag) + 1;
    return size;
}

DMTrackDefinition* __cdecl s3dDefineDMTrack2(T3D_WORLD* world, void* memory, const char* tag, unsigned short count,
                                                      unsigned short frames, unsigned short first, unsigned short scale,
                                                      unsigned int interval, short* list)   /* 0x10014e30 */
{
    DMTrackDefinition* definition;
    DMTrackData2* data;
    char* next;

    if (memory) {
        definition = (DMTrackDefinition*)memory;
    } else {
        definition = (DMTrackDefinition*)t3dAllocateMemory(getTrackSize(tag, count, frames));
        if (!definition)
            return 0;
    }
    data = (DMTrackData2*)(definition + 1);
    definition->data2 = data;
    definition->type = 0x49;
    definition->number = 0;
    definition->tag = 0;
    definition->flags = 0;
    definition->shareCount = 0;
    data->startFrame = first;
    data->updateInterval = interval;
    data->scale = scale;
    data->numFrames = frames;
    data->frames = 0;
    data->numDeformationsPerFrame = count;
    next = (char*)(data + 1);
    if (tag) {
        definition->tag = next;
        next += strlen(tag) + 1;
        strcpy(definition->tag, tag);
    } else {
        definition->tag = 0;
    }
    if (frames && count) {
        data->frames = (short*)next;
        memcpy(next, list, count * frames * 6);
    }
    if (_t3dAddItemToList(world, definition))
        goto failed;
    if (tag && t3dAddEntryToDictionary(world, definition) < 0) {
        _t3dRemoveItemFromList(world, definition);
        goto failed;
    }
    return definition;

failed:
    if (definition && !memory)
        t3dFreeMemory(definition);
    return 0;
}
