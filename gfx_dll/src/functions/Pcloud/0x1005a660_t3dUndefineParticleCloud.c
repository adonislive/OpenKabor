// COMPILE_FLAGS: /O2
/* 0x1005a660 t3dUndefineParticleCloud: frees a particle cloud definition: its blit sprite definition has one user less, and it leaves the
   world's dictionary and list. Gives 0, or -49852 and does nothing while a cloud still uses it (its shareCount is 1 when none does). */
#include "Pcloud.h"

int __cdecl t3dUndefineParticleCloud(T3D_WORLD* world, PCloudDef* definition)
{
    int result;

    if (definition->shareCount != 1)
        return -49852;
    if (definition->blitSpriteDefinition != NULL)
        t3dUnshareObject((T3D_OBJECT*)definition->blitSpriteDefinition);
    if (definition->flags & 1)
        t3dRemoveEntryFromDictionary(world, definition->tag);
    result = _t3dRemoveItemFromList(world, definition);
    if (definition->tag != NULL)
        t3dFreeMemory(definition->tag);
    t3dFreeMemory(definition);
    return result;
}
