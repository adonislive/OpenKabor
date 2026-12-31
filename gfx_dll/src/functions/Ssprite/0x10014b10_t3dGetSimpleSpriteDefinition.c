/* 0x10014b10 t3dGetSimpleSpriteDefinition: the definition that a simple sprite was made of. s3dGetDMSpriteDMRGBTrack has the same code;
   the linker kept one copy. */
#include "Ssprite.h"

SimpleSpriteDefinition* __cdecl t3dGetSimpleSpriteDefinition(SimpleSprite* sprite)   /* 0x10014b10 */
{
    return sprite->definition;
}
