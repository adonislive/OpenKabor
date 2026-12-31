/* 0x1003fa90 t3dSaveAllActorInstances: writes the actors of a world, without the one each definition keeps (defaultInstance). Gives 0,
   or the first error of saveActorInstanceToEnvironment 0x1003fb20, with which it stops. */
#include "worldcache.h"

int __cdecl t3dSaveAllActorInstances(FILE* file, T3D_WORLD* world)   /* 0x1003fa90 */
{
    return saveActors(file, world);
}
