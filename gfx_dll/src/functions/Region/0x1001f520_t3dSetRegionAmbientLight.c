/* 0x1001f520 t3dSetRegionAmbientLight: gives a region another ambient light; the old one has one user less then, the new one one more.
   Gives 0, or -49858 when renderInfo is of an unknown type. light must not be 0; that is not tested. */
#include "Region.h"

int __cdecl t3dSetRegionAmbientLight(T3D_REGION* region, T3D_LIGHTINSTANCE* light)   /* 0x1001f520 */
{
    SkyRegionRenderInfo* sky;
    int result = 0;

    switch (region->renderInfo->type) {
    case 0x25:
        if (region->renderInfo->ambientLight)
            region->renderInfo->ambientLight->shareCount--;
        break;
    case 0x28:
        sky = (SkyRegionRenderInfo*)region->renderInfo;
        if (sky->ambientLight)
            sky->ambientLight->shareCount--;
        break;
    default:
        result = -49858;
        break;
    }
    if (!result) {
        region->renderInfo->ambientLight = light;
        light->shareCount++;
    }
    return result;
}
