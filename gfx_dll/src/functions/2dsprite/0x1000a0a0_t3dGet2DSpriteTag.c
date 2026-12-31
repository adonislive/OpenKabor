/* 0x1000a0a0 t3dGet2DSpriteTag: copies the tag of a 2D sprite to `tag`, which must have room for it; an empty string when there is none.
   Gives 0. t3dGet3DSpriteDefinitionTag has the same code; the linker kept one copy. */
#include "2dsprite.h"

#include <string.h>

int __cdecl t3dGet2DSpriteTag(Sprite2D* sprite, char* tag)   /* 0x1000a0a0 */
{
    if (!sprite->tag) {
        *tag = 0;
        return 0;
    }
    strcpy(tag, sprite->tag);
    return 0;
}
