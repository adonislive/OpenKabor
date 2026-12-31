/* 0x10028a50 t3dCreateZone: a new zone in the world's list, without regions, tag and user data. A zone is a named set of the world's
   regions. */
#include "Zoneapi.h"

void* __cdecl t3dAllocateMemory(unsigned int size);                        /* 0x10081140 */
void __cdecl t3dFreeMemory(void* memory);                                  /* 0x100813a0 */
int __cdecl t3dInitReferenceList(ReferenceList* list, unsigned int count); /* 0x1001eff0 */
int __cdecl _t3dAddItemToList(T3D_WORLD* world, void* item);               /* 0x1001b540 */

Zone* __cdecl t3dCreateZone(T3D_WORLD* world)   /* 0x10028a50 */
{
    Zone* zone = (Zone*)t3dAllocateMemory(sizeof(Zone));

    if (zone) {
        zone->type = 0x44;
        zone->tag = 0;
        zone->flags = 0;
        if (!t3dInitReferenceList(&zone->regions, 10)) {
            if (_t3dAddItemToList(world, zone)) {
                t3dFreeReferenceList(&zone->regions);
                t3dFreeMemory(zone);
                zone = 0;
            }
        }
    }
    return zone;
}
