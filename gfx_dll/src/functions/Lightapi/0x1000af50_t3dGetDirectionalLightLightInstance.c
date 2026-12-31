/* 0x1000af50 t3dGetDirectionalLightLightInstance: the light that a directional light shows. t3dGet3DSpriteCollisionVolume has the same
   code; the linker kept one copy. */
#include "Lightapi.h"

T3D_LIGHTINSTANCE* __cdecl t3dGetDirectionalLightLightInstance(DirectionalLight* light)   /* 0x1000af50 */
{
    return light->light;
}
