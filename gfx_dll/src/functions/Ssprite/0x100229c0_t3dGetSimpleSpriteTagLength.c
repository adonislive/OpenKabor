/* 0x100229c0 t3dGetSimpleSpriteTagLength: how long the tag of a simple sprite is without the 0 at the end, 0 for none.
   t3dGetSimpleSpriteDefinitionTagLength has the same code; the linker kept one copy. */
#include "Ssprite.h"

#include <string.h>

unsigned int __cdecl t3dGetSimpleSpriteTagLength(SimpleSprite* sprite)   /* 0x100229c0 */
{
    if (!sprite->tag)
        return 0;
    return strlen(sprite->tag);
}
