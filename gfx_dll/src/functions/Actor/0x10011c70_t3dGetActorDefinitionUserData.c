/* 0x10011c70 t3dGetActorDefinitionUserData: gives what the caller stored with the definition. t3dGetCompositeSpriteDefinitionDefaultInstance has
   the same code; the linker kept one copy. */
#include "Actor.h"

void* __cdecl t3dGetActorDefinitionUserData(T3D_ACTORDEFINITION* definition)   /* 0x10011c70 */
{
    return definition->userData;
}
