/* 0x10011c70 t3dGetLightDefinition: a light's definition. t3dGetCompositeSpriteDefinitionDefaultInstance has the same code; the linker
   kept one copy. */
#include "Lightapi.h"

T3D_LIGHTDEFINITION* __cdecl t3dGetLightDefinition(T3D_LIGHTINSTANCE* light)   /* 0x10011c70 */
{
    return light->definition;
}
