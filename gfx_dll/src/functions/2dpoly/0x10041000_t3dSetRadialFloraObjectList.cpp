/* 0x10041000 t3dSetRadialFloraObjectList: sets the grass of the zone, a list that stays the caller's. In each piece the number
   of a tag (grassTags) is replaced by the world's texture with that tag, NULL for a number that is none or
   a tag that the world doesn't have; so a list can be given only once. */
// COMPILE_FLAGS: /O2
#include "2dpoly.h"

extern "C" void t3dSetRadialFloraObjectList(T3D_WORLD* world, T3DFloraObject* objects, int count)
{
    int i;

    g_pFloraObjects = objects;
    g_iFloraCount = count;
    for (i = 0; i < g_iFloraCount; i++) {
        if (g_pFloraObjects[i].tag > -1 && g_pFloraObjects[i].tag < 124)
            g_pFloraObjects[i].texture = (T3D_tagBMINFO*)t3dGetPointerFromDictionary(world, grassTags[g_pFloraObjects[i].tag]);
        else
            g_pFloraObjects[i].texture = NULL;
    }
}
