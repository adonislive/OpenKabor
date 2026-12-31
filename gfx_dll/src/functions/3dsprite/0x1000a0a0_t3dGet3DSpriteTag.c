/* 0x1000a0a0 t3dGet3DSpriteTag: copies the tag of a 3D sprite to `tag`, which must have room for it; an empty string when there is none.
   Gives 0. t3dGet3DSpriteDefinitionTag has the same code; the linker kept one copy. */
#include "3dsprite.h"

#include <string.h>

int __cdecl t3dGet3DSpriteTag(Sprite3D* sprite, char* tag)   /* 0x1000a0a0 */
{
    if (!sprite->tag) {
        *tag = 0;
        return 0;
    }
    strcpy(tag, sprite->tag);
    return 0;
}
