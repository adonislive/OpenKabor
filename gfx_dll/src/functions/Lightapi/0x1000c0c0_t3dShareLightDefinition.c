/* 0x1000c0c0 t3dShareLightDefinition: counts one user of a definition more. Gives 0. t3dShareActorDefinition has the same code; the
   linker kept one copy. */
#include "Lightapi.h"

int __cdecl t3dShareLightDefinition(T3D_LIGHTDEFINITION* definition)   /* 0x1000c0c0 */
{
    definition->shareCount++;
    return 0;
}
