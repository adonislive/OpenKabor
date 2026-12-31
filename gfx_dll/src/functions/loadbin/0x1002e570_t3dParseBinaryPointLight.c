/* 0x1002e570 _t3dParseBinaryPointLight: fragment type 0x28, a point light, with the regions it shines in when the file gives
   them. Gives the light from t3dCreatePointLightEx 0x10019e00, 0 when that gives none. */
#include "WorldFile.h"

typedef struct BinaryPointLight {
    int tag;
    int light;                          /* 0x04 */
    unsigned int flags;                 /* 0x08: 0x20: static, 0x40: static influence, 0x80: data has its regions, 0x100: dynamic scene
                                           influence (the functions below that set them) */
    T3D_XYZ position;                   /* 0x0C */
    float radius;                       /* 0x18 */
    unsigned int data[1];               /* 0x1C: 0x80: how many regions, and their numbers */
} BinaryPointLight;

T3D_OBJECT* __cdecl t3dCreatePointLightEx(T3D_WORLD* world, void* light, T3D_XYZ* position, float radius, int addToRegions);   /* 0x10019e00 */
int __cdecl t3dSetPointLightStaticFlag(T3D_OBJECT* light);   /* 0x1001a1f0 */
int __cdecl t3dSetPointLightStaticInfluenceFlag(T3D_OBJECT* light);   /* 0x1001a220 */
int __cdecl t3dAddPointLightToRegion(T3D_WORLD* world, T3D_OBJECT* light, unsigned int number);   /* 0x1001a2c0 */
int __cdecl t3dSetPointLightDynamicSceneInfluenceFlag(T3D_OBJECT* light);   /* 0x1001a250 */

T3D_OBJECT* __cdecl _t3dParseBinaryPointLight(T3D_BINARYLOADCONTEXT* file)   /* 0x1002e570 */
{
    BinaryPointLight* fragment = (BinaryPointLight*)file->fragment;
    unsigned int* data = fragment->data;
    T3D_OBJECT* light;
    unsigned int i;

    if (fragment->flags & 0x80) {
        void* definition = getReference(file, fragment->light);
        light = t3dCreatePointLightEx(file->world, definition, &fragment->position, fragment->radius, 0);
    } else {
        void* definition = getReference(file, fragment->light);
        light = t3dCreatePointLightEx(file->world, definition, &fragment->position, fragment->radius, 1);
    }
    if (light) {
        if (fragment->flags & 0x20)
            t3dSetPointLightStaticFlag(light);
        if (fragment->flags & 0x40)
            t3dSetPointLightStaticInfluenceFlag(light);
        if (fragment->flags & 0x80) {
            for (i = *data++; i > 0; i--)
                t3dAddPointLightToRegion(file->world, light, *data++);
        }
        setFragmentTag(file, light, fragment->tag);
        if (fragment->flags & 0x100)
            t3dSetPointLightDynamicSceneInfluenceFlag(light);
        if (file->loadFlags)
            light->flags |= 0x10;
    }
    return light;
}
