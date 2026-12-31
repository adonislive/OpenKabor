/* 0x1003f9d0 t3dSaveEnvironmentFromList: saves the actors of the world once more each time the list has 0x18, an actor, in it. It reads the list
   as numbers, the types of the objects; nothing else comes from it. Gives 0, or the first error of
   t3dSaveAllActorInstances 0x1003fa90, with which it stops. */
#include "worldcache.h"

int __cdecl t3dSaveEnvironmentFromList(FILE* file, T3D_WORLD* world, int* types, unsigned short count)   /* 0x1003f9d0 */
{
    int result = 0;
    int* at = types;
    unsigned short i;

    for (i = 0; i < count; at++, i++) {
        if (*at == 0x18) {
            result = saveActors(file, world);
            if (result)
                break;
        }
    }
    return result;
}
