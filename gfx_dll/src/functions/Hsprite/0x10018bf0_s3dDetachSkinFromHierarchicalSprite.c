/* 0x10018bf0 s3dDetachSkinFromHierarchicalSprite: takes one skin (from 0) off a hierarchical sprite; it has one user less and is freed
   when that was the last. The skins after it move down one place. Gives 0, or -49858 when there is no such skin. The message it writes
   then is that of s3dAttachSkinToHierarchicalSprite. */
#include <windows.h>
#include "Hsprite.h"

int __cdecl s3dDetachSkinFromHierarchicalSprite(T3D_WORLD* world, unsigned int index, T3D_HIERARCHICALSPRITEINSTANCE* sprite)   /* 0x10018bf0 */
{
    void* skin;

    if (index >= sprite->numSkins) {
        OutputDebugString("s3dAttachSkinToHierarchicalSprite: Unable to allocate new attached skin list\n");
        return -49858;
    }
    skin = sprite->skins[index];
    if (index < sprite->numSkins - 1) {
        memcpy(&sprite->skins[index], &sprite->skins[index + 1], (sprite->numSkins - index - 1) * sizeof(void*));
        memcpy(&sprite->linkUpdatesToDagIndex[index], &sprite->linkUpdatesToDagIndex[index + 1], (sprite->numSkins - index - 1) * sizeof(int));
    }
    t3dUnshareObject(skin);
    s3dDestroyDMSprite(world, skin);
    sprite->numSkins--;
    return 0;
}
