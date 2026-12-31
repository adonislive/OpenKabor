/* 0x1002e800 _t3dParseBinaryDirectionalLightOld: fragment type 0x25, a directional light in the older form, without flags. Gives the light from
   t3dCreateDirectionalLight 0x1001a9a0, 0 when that gives none. */
#include "WorldFile.h"

typedef struct BinaryDirectionalLightOld {
    int tag;
    int light;                          /* 0x04 */
    T3D_XYZ direction;                  /* 0x08 */
    unsigned int numRegions;            /* 0x14 */
    unsigned int regions[1];            /* 0x18: their numbers */
} BinaryDirectionalLightOld;

T3D_OBJECT* __cdecl t3dCreateDirectionalLight(T3D_WORLD* world, void* light, T3D_XYZ* normal);   /* 0x1001a9a0 */
int __cdecl t3dAddDirectionalLightToRegion(T3D_WORLD* world, T3D_OBJECT* light, unsigned int number);   /* 0x1001ac10 */

T3D_OBJECT* __cdecl _t3dParseBinaryDirectionalLightOld(T3D_BINARYLOADCONTEXT* file)   /* 0x1002e800 */
{
    BinaryDirectionalLightOld* fragment = (BinaryDirectionalLightOld*)file->fragment;
    unsigned int* regions = fragment->regions;
    void* definition = getReference(file, fragment->light);
    T3D_OBJECT* light = t3dCreateDirectionalLight(file->world, definition, &fragment->direction);
    unsigned int i;

    if (light) {
        setFragmentTag(file, light, fragment->tag);
        for (i = 0; i < fragment->numRegions; i++)
            t3dAddDirectionalLightToRegion(file->world, light, *regions++);
        if (file->loadFlags)
            light->flags |= 0x10;
    }
    return light;
}
