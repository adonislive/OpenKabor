/* 0x10025680 t3dCreateWorld: a new, empty world. owner is only kept, nothing reads it. If _t3dCreateWorldLists 0x10025220 gave 0,
   it would have freed the world already, and t3dDestroyWorld here would free it once more; but it never does, so that doesn't happen. */
#include "World.h"

void* __cdecl t3dAllocateMemory(unsigned int size);                                 /* 0x10081140 */
int __cdecl t3dAIStubCallback(T3D_DATATYPE* message, T3D_WORLD* world, void* object);  /* 0x1000e860 */
T3D_WORLD* __cdecl _t3dCreateWorldLists(T3D_WORLD* world);          /* 0x10025220 */
void __cdecl t3dDPVSInit(T3D_WORLD* world);                        /* 0x1007e440 */
int __cdecl t3dDestroyWorld(T3D_WORLD* world);                                 /* 0x10025720 */

T3D_WORLD* __cdecl t3dCreateWorld(void* owner)   /* 0x10025680 */
{
    T3D_WORLD* world = (T3D_WORLD*)t3dAllocateMemory(sizeof(T3D_WORLD));

    if (world) {
        world->flags = 0;
        world->type = 0x3a;
        world->owner = owner;
        world->defaultPaletteFileName = 0;
        world->maxTemporaryTagObjects = 0;
        world->numTemporaryTagObjects = 0;
        world->temporaryTagObjects = 0;
        world->unused_04C = 0;
        world->callback = t3dAIStubCallback;
        world->activeAI = 0;
        world->nodes = 0;
        world->nodesOffset = 0;
        world->numVisibleRegions = 0;
        world->visibleFromRegion = -1;
        world->visibleRegionNumbers = 0;
        world->readBuffer = 0;
        if (world == _t3dCreateWorldLists(world)) {
            t3dDPVSInit(world);
        } else {
            t3dDestroyWorld(world);
            world = 0;
        }
    }
    return world;
}
