/* 0x10011c70 t3dGetCompositeSpriteDefinitionDefaultInstance: the default instance of a composite sprite definition: the sprite that new
   ones are copied from. The DLL exports the same code as s3dGetDMRGBTrackNumCyclesToPlay, t3dGetCompositeSpriteSkipFrames and other names
   of other kinds. */
#include "Csprite.h"

CompositeSprite* __cdecl t3dGetCompositeSpriteDefinitionDefaultInstance(CompositeSpriteDefinition* definition)   /* 0x10011c70 */
{
    return definition->defaultInstance;
}
