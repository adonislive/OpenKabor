/* 0x10011cc0 t3dGetCompositeSpriteCurrentFrame: the number of the frame that a composite sprite is at, from 0. The DLL exports the same
   code as t3dGetCompositeSpriteDefinitionNumComponents, s3dGetDMRGBTrackCurrentFrame and other names of other kinds. */
#include "Csprite.h"

unsigned int __cdecl t3dGetCompositeSpriteCurrentFrame(CompositeSprite* sprite)   /* 0x10011cc0 */
{
    return sprite->currentFrame;
}
