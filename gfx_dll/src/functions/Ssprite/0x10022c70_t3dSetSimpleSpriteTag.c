/* 0x10022c70 t3dSetSimpleSpriteTag: gives a simple sprite another tag, or none (0). If it was in the world's dictionary, it goes back in
   with the new tag, unless that is in use already. Always gives 0: the errors it looks for would come from a world without a dictionary,
   and then no tag is in one, or from no memory, and then t3dAllocateMemory 0x10081140 ends the program. It frees the old tag, but the tag
   that t3dCreateSimpleSprite 0x10022a60 gave is a part of the sprite's own memory, so for a sprite that was made with a tag it hands
   free() an address inside that memory: the DLL's own mistake. Neither the DLL nor eqgame calls this function. */
#include "Ssprite.h"

int __cdecl t3dSetSimpleSpriteTag(T3D_WORLD* world, SimpleSprite* sprite, const char* tag)   /* 0x10022c70 */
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
