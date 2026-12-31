/* 0x100242b0 t3dUndefineTrack: frees a definition, its frames and its default instance when nothing else uses them. Gives 0, or -49852 while one
   of the two is still used. */
#include "Track.h"

void __cdecl t3dFreeMemory(void* memory);                                       /* 0x100813a0 */
int __cdecl t3dRemoveEntryFromDictionary(T3D_WORLD* world, const char* tag);    /* 0x10012860 */
int __cdecl _t3dRemoveItemFromList(T3D_WORLD* world, void* item);               /* 0x1001bc40 */

int __cdecl t3dUndefineTrack(T3D_WORLD* world, T3D_TRACKDEFINITION* definition)   /* 0x100242b0 */
{
    T3D_TRACKINSTANCE* track;
    int result;

    track = definition->frames ? definition->frames->defaultInstance : definition->packedFrames->defaultInstance;
    if (definition->shareCount != 1 || track->shareCount != 1)
        return -49852;
    if (track->flags & 1)
        t3dRemoveEntryFromDictionary(world, track->tag);
    _t3dRemoveItemFromList(world, track);
    if (definition->flags & 1)
        t3dRemoveEntryFromDictionary(world, definition->tag);
    result = _t3dRemoveItemFromList(world, definition);
    if (track->tag)
        t3dFreeMemory(track->tag);
    if (definition->frames) {
        t3dFreeMemory(track);
        if (definition->frames->frames)
            t3dFreeMemory(definition->frames->frames);
        if (definition->tag)
            t3dFreeMemory(definition->tag);
    }
    if (!(definition->flags & 0x20))
        t3dFreeMemory(definition);
    return result;
}
