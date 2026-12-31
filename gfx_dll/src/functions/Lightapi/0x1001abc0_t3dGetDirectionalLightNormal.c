/* 0x1001abc0 t3dGetDirectionalLightNormal: copies the direction a directional light shines in to normal. Gives 0. */
#include "Lightapi.h"

int __cdecl t3dGetDirectionalLightNormal(DirectionalLight* light, T3D_XYZ* normal)   /* 0x1001abc0 */
{
    *normal = light->normal;
    return 0;
}
