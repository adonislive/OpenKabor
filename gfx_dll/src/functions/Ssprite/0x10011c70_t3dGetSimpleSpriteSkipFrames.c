/* 0x10011c70 t3dGetSimpleSpriteSkipFrames: whether a simple sprite leaves out frames when it is late (not 0) or shows each one (0).
   t3dGetCompositeSpriteDefinitionDefaultInstance has the same code; the linker kept one copy. */
#include "Ssprite.h"

int __cdecl t3dGetSimpleSpriteSkipFrames(SimpleSprite* sprite)   /* 0x10011c70 */
{
    return sprite->skipFrames;
}
