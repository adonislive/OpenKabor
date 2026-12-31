/* 0x10018ae0 s3dAttachSkinToHierarchicalSprite: gives a hierarchical sprite one more skin (a DM sprite), which has one user more; `link`
   is kept with it and copied with the sprite. Nothing in the DLL goes by it;
   s3dGetSkinAttachedToHierarchicalSpriteLinkUpdatesToDAGIndex 0x10018bc0 hands it out. When the list is full, it
   makes room for two more but counts one. Gives 0, or -49858 when t3dReallocateMemory 0x10081280 can't make that room. If it fails only
   for the second of the two lists, the sprite keeps the address of the old list of skins, which may be freed by then: the DLL's own
   mistake. */
#include <windows.h>
#include "Hsprite.h"

int __cdecl s3dAttachSkinToHierarchicalSprite(T3D_HIERARCHICALSPRITEINSTANCE* sprite, void* skin, int link)   /* 0x10018ae0 */
{
    int result = 0;

    if (sprite->numSkins == sprite->maxSkins) {
        void** skins;
        int* links;

        skins = (void**)t3dReallocateMemory(sprite->skins, (sprite->maxSkins + 2) * sizeof(void*));
        if (!skins) {
            OutputDebugString("s3dAttachSkinToHierarchicalSprite: Unable to allocate new attached skin list\n");
            result = -49858;
            goto done;
        }
        links = (int*)t3dReallocateMemory(sprite->linkUpdatesToDagIndex, (sprite->maxSkins + 2) * sizeof(int));
        if (!links) {
            OutputDebugString("s3dAttachSkinToHierarchicalSprite: Unable to allocate new attached skin link list\n");
            result = -49858;
            goto done;
        }
        sprite->skins = skins;
        sprite->linkUpdatesToDagIndex = links;
        sprite->maxSkins++;
    }
    sprite->skins[sprite->numSkins] = skin;
    t3dShareObject(skin);
    sprite->linkUpdatesToDagIndex[sprite->numSkins] = link;
    sprite->numSkins++;
done:
    return result;
}
