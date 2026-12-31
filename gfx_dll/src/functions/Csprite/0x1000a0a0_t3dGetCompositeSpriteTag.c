/* 0x1000a0a0 t3dGetCompositeSpriteTag: copies the tag of a composite sprite to `tag`, which must have room for it; an empty string when
   there is none. Gives 0. t3dGet3DSpriteDefinitionTag has the same code; the linker kept one copy. */
#include "Csprite.h"

#include <string.h>

int __cdecl t3dGetCompositeSpriteTag(CompositeSprite* sprite, char* tag)   /* 0x1000a0a0 */
{
    if (!sprite->tag) {
        *tag = 0;
        return 0;
    }
    strcpy(tag, sprite->tag);
    return 0;
}
