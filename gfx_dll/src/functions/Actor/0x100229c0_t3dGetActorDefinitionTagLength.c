/* 0x100229c0 t3dGetActorDefinitionTagLength: gives how long the definition's tag is, 0 without one. t3dGetSimpleSpriteDefinitionTagLength has the
   same code; the linker kept one copy. */
#include "Actor.h"

#include <string.h>

unsigned int __cdecl t3dGetActorDefinitionTagLength(T3D_ACTORDEFINITION* definition)   /* 0x100229c0 */
{
    if (!definition->tag)
        return 0;
    return strlen(definition->tag);
}
