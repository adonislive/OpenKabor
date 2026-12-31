/* 0x10028a30 t3dIsZoneValid: 0 when this is a zone (type 0x44), else -49858; t3dIsRegionValid 0x1001f490 gives 1 for a good one instead. */
#include "Zoneapi.h"

int __cdecl t3dIsZoneValid(Zone* zone)   /* 0x10028a30 */
{
    int result = 0;

    if (zone->type != 0x44)
        result = -49858;
    return result;
}
