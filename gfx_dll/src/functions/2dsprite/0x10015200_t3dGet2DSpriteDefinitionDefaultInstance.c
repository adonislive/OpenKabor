/* 0x10015200 t3dGet2DSpriteDefinitionDefaultInstance: the default instance of a 2D sprite definition: the sprite that new ones are
   copied from. s3dGetDMRGBTrackUpdateInterval has the same code; the linker kept one copy. */
#include "2dsprite.h"

Sprite2D* __cdecl t3dGet2DSpriteDefinitionDefaultInstance(Sprite2DDefinition* definition)   /* 0x10015200 */
{
    return definition->defaultInstance;
}
