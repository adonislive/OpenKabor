/* 0x10018bc0 s3dGetSkinAttachedToHierarchicalSpriteLinkUpdatesToDAGIndex: the number that was given with one skin (from 0) of a
   hierarchical sprite when it was attached: by its name, the part up to which the skin wants the updates. -1 when there is no such skin.
   The message it writes then is that of s3dAttachSkinToHierarchicalSprite. */
#include <windows.h>
#include "Hsprite.h"

int __cdecl s3dGetSkinAttachedToHierarchicalSpriteLinkUpdatesToDAGIndex(unsigned int index, T3D_HIERARCHICALSPRITEINSTANCE* sprite)   /* 0x10018bc0 */
{
    if (index >= sprite->numSkins) {
        OutputDebugString("s3dAttachSkinToHierarchicalSprite: Unable to allocate new attached skin list\n");
        return -1;
    }
    return sprite->linkUpdatesToDagIndex[index];
}
