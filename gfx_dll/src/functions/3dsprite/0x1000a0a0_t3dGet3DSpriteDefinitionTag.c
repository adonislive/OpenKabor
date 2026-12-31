/* 0x1000a0a0 t3dGet3DSpriteDefinitionTag: copies the tag of a 3D sprite definition to `tag`, which must have room for it; an empty string
   when there is none. Gives 0. The DLL exports the same code under seventeen other names, for the tags of other types. */
#include "3dsprite.h"

int __cdecl t3dGet3DSpriteDefinitionTag(Sprite3DDefinition* definition, char* tag)   /* 0x1000a0a0 */
{
    if (!definition->tag) {
        *tag = 0;
        return 0;
    }
    strcpy(tag, definition->tag);
    return 0;
}
