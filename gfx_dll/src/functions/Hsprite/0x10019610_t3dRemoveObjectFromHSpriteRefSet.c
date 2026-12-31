/* 0x10019610 t3dRemoveObjectFromHSpriteRefSet: takes an object out of the list of those that refer to a hierarchical sprite; the ones
   after it move down one place. Gives 0, or -49858 when it is not in the list. */
#include "Hsprite.h"

int __cdecl t3dRemoveObjectFromHSpriteRefSet(T3D_HIERARCHICALSPRITEINSTANCE* sprite, void* object)   /* 0x10019610 */
{
    unsigned int i;

    for (i = 0; i < sprite->numRefObjects; i++) {
        if (sprite->refObjects[i] == object) {
            if (i != sprite->numRefObjects - 1)
                memcpy(&sprite->refObjects[i], &sprite->refObjects[i + 1], (sprite->numRefObjects - i - 1) * sizeof(void*));
            sprite->numRefObjects--;
            return 0;
        }
    }
    return -49858;
}
