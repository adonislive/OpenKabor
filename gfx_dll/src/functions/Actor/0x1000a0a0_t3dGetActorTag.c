/* 0x1000a0a0 t3dGetActorTag: copies the actor's tag to `tag`, which must have room for it, or an empty string when it has none. Gives 0.
   t3dGet3DSpriteDefinitionTag has the same code; the linker kept one copy. */
#include "Actor.h"

#include <string.h>

int __cdecl t3dGetActorTag(T3D_ACTORINSTANCE* actor, char* tag)   /* 0x1000a0a0 */
{
    if (!actor->tag) {
        *tag = 0;
        return 0;
    }
    strcpy(tag, actor->tag);
    return 0;
}
