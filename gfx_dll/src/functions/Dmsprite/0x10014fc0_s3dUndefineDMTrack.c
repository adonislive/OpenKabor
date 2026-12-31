/* 0x10014fc0 s3dUndefineDMTrack: frees a definition nothing uses. Gives 0, or -49858 while it is still used. The DLL's own mistake: it
   frees the memory also when s3dDefineDMTrack2 0x10014e30 made the definition in memory of the caller's. The world files' reader, the
   only one in the DLL to make such ones, gives none. */
#include "Dmsprite.h"

int __cdecl s3dUndefineDMTrack(T3D_WORLD* world, DMTrackDefinition* definition)   /* 0x10014fc0 */
{
    int result;
    DMTrackData* data;

    if (definition->shareCount)
        return -49858;
    data = definition->data;
    if (data && data->frames) {
        t3dFreeMemory(data->frames[0]);
        t3dFreeMemory(data->frames);
    }
    if (definition->flags & 1)
        t3dRemoveEntryFromDictionary(world, definition->tag);
    result = _t3dRemoveItemFromList(world, definition);
    if (data && definition->tag)
        t3dFreeMemory(definition->tag);
    t3dFreeMemory(definition);
    return result;
}
