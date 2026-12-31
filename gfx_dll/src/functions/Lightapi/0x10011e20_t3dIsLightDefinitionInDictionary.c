/* 0x10011e20 t3dIsLightDefinitionInDictionary: whether a definition is in the world's dictionary, by its tag.
   t3dIsCompositeSpriteInDictionary has the same code; the linker kept one copy. */
#include "Lightapi.h"

int __cdecl t3dIsLightDefinitionInDictionary(T3D_LIGHTDEFINITION* definition)   /* 0x10011e20 */
{
    return definition->flags & 1;
}
