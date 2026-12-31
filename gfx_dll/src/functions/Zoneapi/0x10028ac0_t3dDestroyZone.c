/* 0x10028ac0 t3dDestroyZone: takes a zone away from its regions, out of the dictionary and out of the world's list, and frees it with its
   tag and its user data. Gives 0. A zone among the active AIs is not taken from there, and its place then points to freed memory: the
   DLL's own mistake; t3dDeactivateAI 0x1000d050 has to come first. */
#include "Zoneapi.h"

void __cdecl t3dFreeMemory(void* memory);                                      /* 0x100813a0 */
int __cdecl t3dRemoveEntryFromDictionary(T3D_WORLD* world, const char* tag);   /* 0x10012860 */
int __cdecl _t3dRemoveItemFromList(T3D_WORLD* world, void* item);              /* 0x1001bc40 */

int __cdecl t3dDestroyZone(T3D_WORLD* world, Zone* zone)   /* 0x10028ac0 */
{
    T3D_REGION** regions;
    T3D_REGION** end;
    T3D_REGION* region;
    T3D_REGIONDYNAMICINFO* contents;
    ReferenceList* zones;
    int result, position;
    ReferenceList* list = &zone->regions;

    for (regions = (T3D_REGION**)list->references, end = regions + list->numReferences; regions < end; regions++) {
        region = *regions;
        contents = region->dynamicInfo;
        switch (contents->type) {
        case 0x27:
        case 0x29:
            zones = &contents->zones;
            if (t3dFindReferenceInSortedList(zone, zones, &position) == 1) {
                if (t3dRemoveElementFromReferenceList(position, zones))
                    return -49858;
            }
            break;
        }
    }
    if (zone->flags & 1)
        t3dRemoveEntryFromDictionary(world, zone->tag);
    result = _t3dRemoveItemFromList(world, zone);
    t3dFreeReferenceList(list);
    if (zone->tag)
        t3dFreeMemory(zone->tag);
    if (zone->userData)
        t3dFreeMemory(zone->userData);
    t3dFreeMemory(zone);
    return result;
}
