/* 0x10021710 s3dDestroyStringSprite: frees a string sprite, counts one user less for its font, and takes it out of the world's list and
   dictionary. Gives 0. For an object of a type that has no list it gives -49858. The DLL's own mistake: the text is
   freed already then, and the rest stays in memory. */
// COMPILE_FLAGS: /O2
#include "S3dfontt.h"

extern "C" int s3dDestroyStringSprite(T3D_WORLD* world, S3D_STRINGSPRITE* sprite)   /* 0x10021710 */
{
    int result = 0;

    if (sprite->text)
        t3dFreeMemory(sprite->text);
    t3dUnshareObject(sprite->font);
    if (sprite->flags & 1)
        t3dRemoveEntryFromDictionary(world, sprite->tag);
    if (_t3dRemoveItemFromList(world, sprite)) {
        result = -49858;
        goto done;
    }
    if (sprite->tag)
        t3dFreeMemory(sprite->tag);
    t3dFreeMemory(sprite);
done:
    return result;
}
