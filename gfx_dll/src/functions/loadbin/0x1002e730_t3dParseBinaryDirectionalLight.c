/* 0x1002e730 _t3dParseBinaryDirectionalLight: fragment type 0x2B, a directional light and the regions it shines in. Gives the light from
   t3dCreateDirectionalLight 0x1001a9a0, 0 when that gives none. */
#include "WorldFile.h"

typedef struct BinaryDirectionalLight {
    int tag;
    int light;                          /* 0x04 */
    unsigned int flags;                 /* 0x08: 0x20: static (t3dSetDirectionalLightStaticFlag) */
    T3D_XYZ direction;                  /* 0x0C */
    unsigned int numRegions;            /* 0x18 */
    unsigned int regions[1];            /* 0x1C: their numbers */
} BinaryDirectionalLight;

T3D_OBJECT* __cdecl t3dCreateDirectionalLight(T3D_WORLD* world, void* light, T3D_XYZ* normal);   /* 0x1001a9a0 */
int __cdecl t3dSetDirectionalLightStaticFlag(T3D_OBJECT* light);   /* 0x1001a1f0 */
int __cdecl t3dAddDirectionalLightToRegion(T3D_WORLD* world, T3D_OBJECT* light, unsigned int number);   /* 0x1001ac10 */

T3D_OBJECT* __cdecl _t3dParseBinaryDirectionalLight(T3D_BINARYLOADCONTEXT* file)   /* 0x1002e730 */
{
    BinaryDirectionalLight* fragment = (BinaryDirectionalLight*)file->fragment;
    unsigned int* regions = fragment->regions;
    void* definition = getReference(file, fragment->light);
    T3D_OBJECT* light = t3dCreateDirectionalLight(file->world, definition, &fragment->direction);
    unsigned int i;

    if (light) {
        if (fragment->flags & 0x20)
            t3dSetDirectionalLightStaticFlag(light);
        setFragmentTag(file, light, fragment->tag);
        for (i = 0; i < fragment->numRegions; i++)
            t3dAddDirectionalLightToRegion(file->world, light, *regions++);
        if (file->loadFlags)
            light->flags |= 0x10;
    }
    return light;
}
