/* 0x10025220 _t3dCreateWorldLists: makes a new world's lists, one for each type of object with room for the number given here to
   start with, and its dictionary. Gives the world. For a failure it would destroy the world and give 0, but t3dAllocateMemory 0x10081140
   never gives 0 for less than 100 MB (it ends the program when memory runs out), so that doesn't happen. */
#include "World.h"

void* __cdecl t3dAllocateMemory(unsigned int size);                                 /* 0x10081140 */
int __cdecl _t3dCreateList(T3D_WORLD* world, int type, unsigned int room);   /* 0x1001ae50 */
int __cdecl t3dInitReferenceList(ReferenceList* list, unsigned int count); /* 0x1001eff0 */
int __cdecl _t3dCreateActiveAIList(T3D_WORLD* world);                       /* 0x1000afb0 */
int __cdecl t3dCreateDictionary(T3D_WORLD* world);                             /* 0x10011e60 */
int __cdecl t3dDestroyWorld(T3D_WORLD* world);                                 /* 0x10025720 */

T3D_WORLD* __cdecl _t3dCreateWorldLists(T3D_WORLD* world)   /* 0x10025220 */
{
    world->nodeStack = t3dAllocateMemory(8 * sizeof(WorldNode*));
    if (!world->nodeStack)
        goto failed;
    world->maxNodeStack = 8;
    world->keepTexturePalettes = 0;
    world->constantAmbient[2] = 0;
    world->constantAmbient[1] = 0;
    world->constantAmbient[0] = 0;
    world->specialAmbient[2] = 0;
    world->specialAmbient[1] = 0;
    world->specialAmbient[0] = 0;
    if (_t3dCreateList(world, 0x03, 20))    /* sphere list definitions */
        goto failed;
    if (_t3dCreateList(world, 0x01, 20))    /* polyhedron definitions */
        goto failed;
    if (_t3dCreateList(world, 0x05, 10000))    /* simple sprite definitions */
        goto failed;
    if (_t3dCreateList(world, 0x07, 80))    /* blit sprite definitions */
        goto failed;
    if (_t3dCreateList(world, 0x09, 20))    /* 2D sprite definitions */
        goto failed;
    if (_t3dCreateList(world, 0x0b, 20))    /* 3D sprite definitions */
        goto failed;
    if (_t3dCreateList(world, 0x11, 20))    /* composite sprite definitions */
        goto failed;
    if (_t3dCreateList(world, 0x13, 400))    /* hierarchical sprite definitions */
        goto failed;
    if (_t3dCreateList(world, 0x15, 350000))    /* track definitions */
        goto failed;
    if (_t3dCreateList(world, 0x1c, 500))    /* light definitions */
        goto failed;
    if (_t3dCreateList(world, 0x04, 100))    /* sphere lists */
        goto failed;
    if (_t3dCreateList(world, 0x02, 100))    /* polyhedrons */
        goto failed;
    if (_t3dCreateList(world, 0x06, 25000))    /* simple sprites */
        goto failed;
    if (_t3dCreateList(world, 0x08, 400))    /* blit sprites */
        goto failed;
    if (_t3dCreateList(world, 0x0a, 100))    /* 2D sprites */
        goto failed;
    if (_t3dCreateList(world, 0x0c, 100))    /* 3D sprites */
        goto failed;
    if (_t3dCreateList(world, 0x12, 100))    /* composite sprites */
        goto failed;
    if (_t3dCreateList(world, 0x14, 900))    /* hierarchical sprites */
        goto failed;
    if (_t3dCreateList(world, 0x16, 700000))    /* tracks */
        goto failed;
    if (_t3dCreateList(world, 0x17, 1000))    /* actor definitions */
        goto failed;
    if (_t3dCreateList(world, 0x18, 1000))    /* actors */
        goto failed;
    if (_t3dCreateList(world, 0x4c, 200))    /* particle cloud definitions */
        goto failed;
    if (_t3dCreateList(world, 0x4d, 800))    /* particle clouds */
        goto failed;
    if (_t3dCreateList(world, 0x19, 2000))    /* regions */
        goto failed;
    if (_t3dCreateList(world, 0x1a, 100))    /* AIs */
        goto failed;
    if (_t3dCreateList(world, 0x1b, 20000))    /* bitmaps */
        goto failed;
    if (_t3dCreateList(world, 0x1d, 50))    /* lights */
        goto failed;
    if (_t3dCreateList(world, 0x1e, 100))    /* point lights */
        goto failed;
    if (_t3dCreateList(world, 0x1f, 20))    /* directional lights */
        goto failed;
    if (_t3dCreateList(world, 0x23, 20))    /* palettes */
        goto failed;
    if (_t3dCreateList(world, 0x24, 20))    /* nothing makes these (World.h) */
        goto failed;
    if (_t3dCreateList(world, 0x44, 20))    /* zones */
        goto failed;
    if (t3dInitReferenceList(&world->zoneReferenceList, 100))
        goto failed;
    if (_t3dCreateList(world, 0x45, 16000))    /* materials */
        goto failed;
    if (_t3dCreateList(world, 0x46, 1200))    /* material palettes */
        goto failed;
    if (_t3dCreateList(world, 0x47, 2000))    /* DM sprite definitions */
        goto failed;
    if (_t3dCreateList(world, 0x48, 2000))    /* DM sprites */
        goto failed;
    if (_t3dCreateList(world, 0x49, 20))    /* DM track definitions */
        goto failed;
    if (_t3dCreateList(world, 0x4a, 20))    /* DM tracks */
        goto failed;
    if (_t3dCreateList(world, 0x4e, 20))    /* DM RGB track definitions */
        goto failed;
    if (_t3dCreateList(world, 0x4f, 20))    /* DM RGB tracks */
        goto failed;
    if (_t3dCreateList(world, 0x50, 20))    /* font textures */
        goto failed;
    if (_t3dCreateList(world, 0x51, 20))    /* string sprites */
        goto failed;
    if (_t3dCreateList(world, 0x53, 2000))    /* allocation pools */
        goto failed;
    world->availablePools = 0;
    world->availablePoolsKind1 = 0;
    world->regionNumberMemory = 0;
    world->clipSegmentStack = 0;
    if (_t3dCreateActiveAIList(world))
        goto failed;
    if (!t3dCreateDictionary(world)) {
        world->unused_044 = 0;
        return world;
    }

failed:
    t3dDestroyWorld(world);
    return 0;
}
