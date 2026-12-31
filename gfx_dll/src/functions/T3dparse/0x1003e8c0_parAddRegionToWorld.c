/* 0x1003e8c0 parAddRegionToWorld: puts a region in the world's list and its tag in the dictionary; returns 1 when the tag is in use
   already; the region stays in the list all the same. */
#include "T3dparse.h"
#include "Object.h"
#include "Zoneapi.h"

int __cdecl _t3dAddItemToList(T3D_WORLD* world, T3D_OBJECT* item);            /* 0x1001b540 */
int __cdecl t3dAddEntryToDictionary(T3D_WORLD* world, void* object);               /* 0x10011f70 */

int __cdecl parAddRegionToWorld(T3D_PARSECONTEXT* parser, T3D_REGION* region)   /* 0x1003e8c0 */
{
    T3D_WORLD* world = parser->world;

    if (_t3dAddItemToList(world, (T3D_OBJECT*)region)) {
        _t3dParseError(parser, "could not add region to list");
        return 1;
    }
    if (t3dGetPointerFromDictionary(world, region->tag)) {
        _t3dParseError(parser, "region tag is already in use");
        return 1;
    }
    if (t3dAddEntryToDictionary(world, region) < 0) {
        _t3dParseError(parser, "parAddRegionToWorld: could not add region to dictionary");
        return 1;
    }
    return 0;
}
