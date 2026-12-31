/* 0x1002e6a0 _t3dParseBinaryPointLightOld: fragment type 0x1D, a point light in the older form, without flags and regions. Gives the light from
   t3dCreatePointLightEx 0x10019e00, 0 when that gives none. */
#include "WorldFile.h"

typedef struct BinaryPointLightOld {
    int tag;
    int light;                          /* 0x04 */
    T3D_XYZ position;                   /* 0x08 */
    float radius;                       /* 0x14 */
} BinaryPointLightOld;

T3D_OBJECT* __cdecl t3dCreatePointLightEx(T3D_WORLD* world, void* light, T3D_XYZ* position, float radius, int addToRegions);   /* 0x10019e00 */

T3D_OBJECT* __cdecl _t3dParseBinaryPointLightOld(T3D_BINARYLOADCONTEXT* file)   /* 0x1002e6a0 */
{
    BinaryPointLightOld* fragment = (BinaryPointLightOld*)file->fragment;
    void* definition = getReference(file, fragment->light);
    T3D_OBJECT* light = t3dCreatePointLightEx(file->world, definition, &fragment->position, fragment->radius, 1);

    if (light) {
        setFragmentTag(file, light, fragment->tag);
        if (file->loadFlags)
            light->flags |= 0x10;
    }
    return light;
}
