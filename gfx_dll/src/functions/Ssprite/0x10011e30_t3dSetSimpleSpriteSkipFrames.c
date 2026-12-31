/* 0x10011e30 t3dSetSimpleSpriteSkipFrames: sets whether a simple sprite leaves out frames when it is late (not 0) or shows each one (0).
   Gives 0. t3dSetCompositeSpriteSkipFrames has the same code; the linker kept one copy. */
#include "Ssprite.h"

int __cdecl t3dSetSimpleSpriteSkipFrames(SimpleSprite* sprite, int skip)   /* 0x10011e30 */
{
    sprite->skipFrames = skip;
    return 0;
}
