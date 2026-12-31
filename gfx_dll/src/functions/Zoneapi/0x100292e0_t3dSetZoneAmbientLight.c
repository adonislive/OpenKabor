/* 0x100292e0 t3dSetZoneAmbientLight: gives all of a zone's regions this ambient light. light must not be 0. Gives 0, or -49858 at the
   first region that does not take it; the ones before it have it then. */
#include "Zoneapi.h"

int __cdecl t3dSetRegionAmbientLight(T3D_REGION* region, struct T3D_tagLIGHTINSTANCE* light);         /* 0x1001f520 */

int __cdecl t3dSetZoneAmbientLight(T3D_WORLD* world, Zone* zone, struct T3D_tagLIGHTINSTANCE* light)   /* 0x100292e0 */
{
    int result = 0;
    T3D_REGION** regions;
    T3D_REGION** end;
    T3D_REGION* region;

    for (regions = (T3D_REGION**)zone->regions.references, end = regions + zone->regions.numReferences; regions < end; regions++) {
        region = *regions;
        if (t3dSetRegionAmbientLight(region, light)) {
            result = -49858;
            break;
        }
    }
    return result;
}
