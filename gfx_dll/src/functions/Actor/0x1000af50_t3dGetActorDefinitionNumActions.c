/* 0x1000af50 t3dGetActorDefinitionNumActions: gives how many actions the definition has. t3dGet3DSpriteCollisionVolume has the same code;
   the linker kept one copy. */
#include "Actor.h"

unsigned int __cdecl t3dGetActorDefinitionNumActions(T3D_ACTORDEFINITION* definition)   /* 0x1000af50 */
{
    return definition->numActions;
}
