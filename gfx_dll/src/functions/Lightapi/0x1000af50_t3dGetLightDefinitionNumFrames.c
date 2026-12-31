/* 0x1000af50 t3dGetLightDefinitionNumFrames: how many frames a definition has. t3dGet3DSpriteCollisionVolume has the same code; the
   linker kept one copy. */
#include "Lightapi.h"

unsigned int __cdecl t3dGetLightDefinitionNumFrames(T3D_LIGHTDEFINITION* definition)   /* 0x1000af50 */
{
    return definition->numFrames;
}
