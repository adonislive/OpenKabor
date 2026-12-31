/* 0x10022be0 t3dDestroySimpleSprite: frees a simple sprite when nothing uses it, but not memory that the caller gave (flag 0x20); its
   definition has one user less. Gives 0, or -49851 while it is still used. A tag that t3dSetSimpleSpriteTag 0x10022c70 gave it has
   memory of its own, and that is never freed: the DLL's own mistake. */
#include "Ssprite.h"

int __cdecl t3dDestroySimpleSprite(T3D_WORLD* world, SimpleSprite* sprite)   /* 0x10022be0 */
{
    int result;

    if (sprite->shareCount > 0) {
        result = -49851;
        goto done;
    }
    sprite->definition->shareCount--;
    if (sprite->flags & 1)
        t3dRemoveEntryFromDictionary(world, sprite->tag);
    result = _t3dRemoveItemFromList(world, sprite);
    if (!(sprite->flags & 0x20))
        t3dFreeMemory(sprite);
done:
    return result;
}
