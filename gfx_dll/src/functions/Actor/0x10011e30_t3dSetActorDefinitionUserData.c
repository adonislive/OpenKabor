/* 0x10011e30 t3dSetActorDefinitionUserData: stores a pointer of the caller's with the definition. Gives 0. t3dSetCompositeSpriteSkipFrames has the
   same code; the linker kept one copy. */
#include "Actor.h"

int __cdecl t3dSetActorDefinitionUserData(T3D_ACTORDEFINITION* definition, void* data)   /* 0x10011e30 */
{
    definition->userData = data;
    return 0;
}
