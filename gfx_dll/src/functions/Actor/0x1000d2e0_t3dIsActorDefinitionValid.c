/* 0x1000d2e0 t3dIsActorDefinitionValid: gives 0 when this is an actor definition by its type, -49858 when it is not. */
#include "Actor.h"

int __cdecl t3dIsActorDefinitionValid(T3D_ACTORDEFINITION* definition)   /* 0x1000d2e0 */
{
    int result = 0;

    if (definition->type != 0x17)
        result = -49858;
    return result;
}
