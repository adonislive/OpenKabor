/* 0x10022c70 t3dSetCompositeSpriteTag: gives a composite sprite another tag, or none (0). If it was in the world's dictionary, it goes
   back in with the new tag, unless that is in use already. Always gives 0: the errors it looks for would come from a world without a
   dictionary, and then no tag is in one, or from no memory, and then t3dAllocateMemory 0x10081140 ends the program. t3dSetSimpleSpriteTag
   has the same code; the linker kept one copy. */
#include "Csprite.h"

#include <string.h>

int __cdecl t3dSetCompositeSpriteTag(T3D_WORLD* world, CompositeSprite* sprite, const char* tag)   /* 0x10022c70 */
{
    int result = 0;
    int listed = sprite->flags & 1;

    if (listed) {
        result = t3dRemoveEntryFromDictionary(world, sprite->tag);
        if (result)
            goto done;
    }
    if (sprite->tag)
        t3dFreeMemory(sprite->tag);
    if (tag) {
        sprite->tag = (char*)t3dAllocateMemory(strlen(tag) + 1);
        if (!sprite->tag) {
            result = -1;
            goto done;
        }
        strcpy(sprite->tag, tag);
        if (listed && !t3dGetPointerFromDictionary(world, tag)) {
            result = t3dAddEntryToDictionary(world, sprite);
            if (result < 0)
                goto done;
        }
    } else {
        sprite->tag = 0;
    }
    done:
    return result;
}
