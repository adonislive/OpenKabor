/* 0x10011a60 t3dUnshareActorDefinition: counts one user less for the definition, and does not free it at 0. Gives 0. t3dUnshareCompositeSprite
   has the same code; the linker kept one copy. */
#include "Actor.h"

int __cdecl t3dUnshareActorDefinition(T3D_ACTORDEFINITION* definition)   /* 0x10011a60 */
{
    definition->shareCount--;
    return 0;
}
