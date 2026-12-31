/* 0x100229c0 t3dGetSimpleSpriteDefinitionTagLength: how long the tag of a simple sprite definition is without the 0 at the end, 0 for
   none. */
#include "Ssprite.h"

unsigned int __cdecl t3dGetSimpleSpriteDefinitionTagLength(SimpleSpriteDefinition* definition)   /* 0x100229c0 */
{
    if (!definition->tag)
        return 0;
    return strlen(definition->tag);
}
