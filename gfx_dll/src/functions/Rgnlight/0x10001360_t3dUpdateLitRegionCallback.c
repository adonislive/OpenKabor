/* 0x10001360 _t3dUpdateLitRegionCallback: puts a point light into a region's contents and the region into the light's list, each at the end
   (_t3dUpdateLitRegions hands it to _t3dTraverseProximalRegions). A region whose dynamicInfo has no lights is passed over. Gives 0, or
   -49858 when one of the two lists can't grow because memory is short. The DLL's own mistake: when that is the light's list, the region has
   the light already, and _t3dRemoveFromLitRegions 0x10001280, which goes by the light's list, leaves it there. The name is the Mac client's,
   whose function has the same body. */
#include "Rgnlight.h"

int __cdecl _t3dUpdateLitRegionCallback(T3D_WORLD* world, T3D_REGION* region, void* data)   /* 0x10001360 */
{
    int result = 0;
    T3D_POINTLIGHT* light = (T3D_POINTLIGHT*)data;
    T3D_REGIONDYNAMICINFO* contents = region->dynamicInfo;
    unsigned int room;
    void* list;

    switch (contents->type) {
    case 0x27:
    case 0x29:
        if (contents->numLights >= contents->maxLights) {
            room = contents->maxLights / 4 + contents->maxLights + 1;
            list = t3dReallocateMemory(contents->lights, room * sizeof(struct WorldLight*));
            if (!list) {
                result = -49858;
                goto done;
            }
            contents->maxLights = room;
            contents->lights = (struct WorldLight**)list;
        }
        contents->lights[contents->numLights] = (struct WorldLight*)light;
        contents->numLights++;
        if (light->numRegions >= light->maxRegions) {
            room = light->maxRegions / 4 + light->maxRegions + 1;
            list = t3dReallocateMemory(light->regionNumbers, room * sizeof(unsigned int));
            if (!list) {
                result = -49858;
                goto done;
            }
            light->maxRegions = room;
            light->regionNumbers = (unsigned int*)list;
        }
        light->regionNumbers[light->numRegions] = region->number;
        light->numRegions++;
        break;
    }
done:
    return result;
}
