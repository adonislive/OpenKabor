/* 0x10019ac0 t3dIsLightDefinitionValid: 0 when this is a light definition, else -49858. */
#include "Lightapi.h"

int __cdecl t3dIsLightDefinitionValid(T3D_LIGHTDEFINITION* definition)   /* 0x10019ac0 */
{
    int result = 0;

    if (definition->type != 0x1c)
        result = -49858;
    return result;
}
