/* 0x10040320 t3dSaveCachedWorld: writes the size of the world's record and the record, its pointers as they are. Nothing reads it
   back: t3dLoadCachedWorld 0x100403a0 does nothing. Always 0; whether the file could be made is not tested: the DLL's own mistake. */
#include "worldcache.h"

int __cdecl t3dSaveCachedWorld(const char* name, T3D_WORLD* world)   /* 0x10040320 */
{
    int size;
    int result;
    int i;
    FILE* file = fopen(name, "wb+");

    size = sizeof(T3D_WORLD);
    result = fwrite(&size, sizeof(size), 1, file);
    if (result > 0)
        result = fwrite(world, sizeof(T3D_WORLD), 1, file);
    fclose(file);
    if (result > 0)
        result = 0;
    if (result == 0) {
        if (world->actorInstanceList) {
            size = world->numActorInstances;
            for (i = 0; i < size; i++)      /* does nothing */
                ;
        }
    }
    return 0;
}
