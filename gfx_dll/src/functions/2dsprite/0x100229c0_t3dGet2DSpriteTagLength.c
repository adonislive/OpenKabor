/* 0x100229c0 t3dGet2DSpriteTagLength: how long the tag of a 2D sprite is without the 0 at the end, 0 for none.
   t3dGetSimpleSpriteDefinitionTagLength has the same code; the linker kept one copy. */
#include "2dsprite.h"

#include <string.h>

unsigned int __cdecl t3dGet2DSpriteTagLength(Sprite2D* sprite)   /* 0x100229c0 */
{
    if (!sprite->tag)
        return 0;
    return strlen(sprite->tag);
}
