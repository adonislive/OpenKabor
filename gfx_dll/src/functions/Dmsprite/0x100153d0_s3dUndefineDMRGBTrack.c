/* 0x100153d0 s3dUndefineDMRGBTrack: frees a definition nothing uses. Gives 0, or -49858 while it is still used. */
#include "Dmsprite.h"

int __cdecl s3dUndefineDMRGBTrack(T3D_WORLD* world, DMRGBTrackDefinition* definition)   /* 0x100153d0 */
{
    int result;

    if (definition->shareCount)
        return -49858;
    if (definition->frames) {
        t3dFreeMemory(definition->frames[0]);
        t3dFreeMemory(definition->frames);
    }
    if (definition->flags & 1)
        t3dRemoveEntryFromDictionary(world, definition->tag);
    result = _t3dRemoveItemFromList(world, definition);
    if (definition->tag)
        t3dFreeMemory(definition->tag);
    t3dFreeMemory(definition);
    return result;
}
