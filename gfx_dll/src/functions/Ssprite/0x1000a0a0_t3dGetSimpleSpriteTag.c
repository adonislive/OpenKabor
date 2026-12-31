/* 0x1000a0a0 t3dGetSimpleSpriteTag: copies the tag of a simple sprite to `tag`, which must have room for it; an empty string when there
   is none. Gives 0. t3dGet3DSpriteDefinitionTag has the same code; the linker kept one copy. */
#include "Ssprite.h"

#include <string.h>

int __cdecl t3dGetSimpleSpriteTag(SimpleSprite* sprite, char* tag)   /* 0x1000a0a0 */
{
    if (!sprite->tag) {
        *tag = 0;
        return 0;
    }
    strcpy(tag, sprite->tag);
    return 0;
}
