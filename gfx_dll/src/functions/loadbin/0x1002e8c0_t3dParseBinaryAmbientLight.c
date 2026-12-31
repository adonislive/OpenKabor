/* 0x1002e8c0 _t3dParseBinaryAmbientLight: fragment type 0x2A: makes a light the ambient light of some regions. Gives the
   light, 0 when there is none of that tag or number. */
#include "WorldFile.h"

typedef struct BinaryAmbientLight {
    int tag;
    int light;                          /* 0x04 */
    unsigned int flags;                 /* 0x08: by its place, as in the point light's; not used here, and 0 in all of the game's files */
    unsigned int numRegions;            /* 0x0C */
    unsigned int regions[1];            /* 0x10: their numbers */
} BinaryAmbientLight;

void* __cdecl t3dGetRegionFromRegionNumber(T3D_WORLD* world, unsigned int number);   /* 0x1001f430 */
int __cdecl t3dSetRegionAmbientLight(void* region, T3D_OBJECT* light);   /* 0x1001f520 */

T3D_OBJECT* __cdecl _t3dParseBinaryAmbientLight(T3D_BINARYLOADCONTEXT* file)   /* 0x1002e8c0 */
{
    BinaryAmbientLight* fragment = (BinaryAmbientLight*)file->fragment;
    unsigned int* regions = fragment->regions;
    T3D_OBJECT* light = (T3D_OBJECT*)getReference(file, fragment->light);
    unsigned int i;

    if (light) {
        setFragmentTag(file, light, fragment->tag);
        for (i = 0; i < fragment->numRegions; i++)
            t3dSetRegionAmbientLight(t3dGetRegionFromRegionNumber(file->world, *regions++), light);
        if (file->loadFlags)
            light->flags |= 0x10;
    }
    return light;
}
