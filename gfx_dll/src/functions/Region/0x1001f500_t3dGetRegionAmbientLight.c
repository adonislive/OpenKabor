/* 0x1001f500 t3dGetRegionAmbientLight: a region's ambient light, or 0 when it has none. */
#include "Region.h"

T3D_LIGHTINSTANCE* __cdecl t3dGetRegionAmbientLight(T3D_REGION* region)   /* 0x1001f500 */
{
    switch (region->renderInfo->type) {
    case 0x25:
        return region->renderInfo->ambientLight;
    case 0x28:
        return ((SkyRegionRenderInfo*)region->renderInfo)->ambientLight;
    }
    return 0;
}
