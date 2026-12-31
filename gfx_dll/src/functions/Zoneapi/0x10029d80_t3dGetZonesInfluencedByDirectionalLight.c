/* 0x10029d80 t3dGetZonesInfluencedByDirectionalLight: fills list with the zones that a directional light shines in, each once. Gives 0,
   or -49858 when list can't grow because memory is short. t3dGetZonesInfluencedByPointLight has the same code; the linker kept one copy. */
#include "Zoneapi.h"

int __cdecl t3dGetZonesInfluencedByDirectionalLight(T3D_WORLD* world, WorldLight* light, ReferenceList* list)   /* 0x10029d80 */
{
    int result = 0;
    unsigned int* numbers;
    unsigned int* end;
    T3D_REGION* region;
    T3D_REGIONDYNAMICINFO* contents;
    void** zones;
    void** zonesEnd;
    void* zone;
    int position;

    t3dClearReferenceList(list);
    for (numbers = light->regionNumbers, end = numbers + light->numRegions; numbers < end; numbers++) {
        region = WORLD_REGION(world, *numbers);
        contents = region->dynamicInfo;
        for (zones = contents->zones.references, zonesEnd = zones + contents->zones.numReferences; zones < zonesEnd; zones++) {
            zone = *zones;
            if (!t3dFindReferenceInSortedList(zone, list, &position)) {
                if (t3dInsertReferenceIntoList(zone, list, position)) {
                    result = -49858;
                    goto done;
                }
            }
        }
    }
done:
    return result;
}
