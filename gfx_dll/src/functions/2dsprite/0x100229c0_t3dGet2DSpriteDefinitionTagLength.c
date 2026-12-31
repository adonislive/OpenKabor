/* 0x100229c0 t3dGet2DSpriteDefinitionTagLength: how long the tag of a 2D sprite definition is without the 0 at the end, 0 for none.
   t3dGetSimpleSpriteDefinitionTagLength has the same code; the linker kept one copy. */
#include "2dsprite.h"

#include <string.h>

unsigned int __cdecl t3dGet2DSpriteDefinitionTagLength(Sprite2DDefinition* definition)   /* 0x100229c0 */
{
    if (!definition->tag)
        return 0;
    return strlen(definition->tag);
}
