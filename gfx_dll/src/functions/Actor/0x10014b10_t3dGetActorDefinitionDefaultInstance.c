/* 0x10014b10 t3dGetActorDefinitionDefaultInstance: gives the actor that stands for the definition; new actors start as copies of it.
   s3dGetDMSpriteDMRGBTrack has the same code; the linker kept one copy. */
#include "Actor.h"

T3D_ACTORINSTANCE* __cdecl t3dGetActorDefinitionDefaultInstance(T3D_ACTORDEFINITION* definition)   /* 0x10014b10 */
{
    return definition->defaultInstance;
}
