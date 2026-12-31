/* 0x10011e30 t3dSetCompositeSpriteSkipFrames: sets whether a composite sprite leaves out frames when it is late (not 0) or shows each
   one (0). Gives 0. The DLL exports the same code as t3dSetActorDefinitionUserData and t3dSetSimpleSpriteSkipFrames too. */
#include "Csprite.h"

int __cdecl t3dSetCompositeSpriteSkipFrames(CompositeSprite* sprite, int skip)   /* 0x10011e30 */
{
    sprite->skipFrames = skip;
    return 0;
}
