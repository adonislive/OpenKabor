/* 0x10001280 _t3dRemoveFromLitRegions: takes a point light or a directional light out of the contents of every region in its list
   and empties the list. Gives 0. The DLL's own mistake: for an object of another type both pointers are never set, but read all the same.
   The name is the Mac client's, whose function has the same body. */
#include "Rgnlight.h"

int __cdecl _t3dRemoveFromLitRegions(T3D_WORLD* world, void* light)   /* 0x10001280 */
{
    unsigned int* place;
    unsigned int* end;
    T3D_REGION* region;
    T3D_REGIONDYNAMICINFO* contents;
    struct WorldLight** item;
    struct WorldLight** last;

    switch (*(int*)light) {
    case 0x1e:
        place = ((T3D_POINTLIGHT*)light)->regionNumbers;
        end = place + ((T3D_POINTLIGHT*)light)->numRegions;
        ((T3D_POINTLIGHT*)light)->numRegions = 0;
        break;
    case 0x1f:
        place = ((DirectionalLight*)light)->regionNumbers;
        end = place + ((DirectionalLight*)light)->numRegions;
        ((DirectionalLight*)light)->numRegions = 0;
        break;
    }
    for (; place < end; place++) {
        region = WORLD_REGION(world, *place);
        switch (region->dynamicInfo->type) {
        case 0x27:
        case 0x29:
            contents = region->dynamicInfo;
            for (item = contents->lights, last = item + contents->numLights; item < last; item++) {
                if (*item == (struct WorldLight*)light) {
                    for (last--; item < last; item++)
                        *item = item[1];
                    contents->numLights--;
                    break;
                }
            }
            break;
        }
    }
    return 0;
}
