/* 0x10018b90 s3dGetSkinAttachedToHierarchicalSprite: one skin (from 0) of a hierarchical sprite, or 0 when there is no such skin. The
   message it writes then is that of s3dAttachSkinToHierarchicalSprite. */
#include <windows.h>
#include "Hsprite.h"

void* __cdecl s3dGetSkinAttachedToHierarchicalSprite(unsigned int index, T3D_HIERARCHICALSPRITEINSTANCE* sprite)   /* 0x10018b90 */
{
    if (index >= sprite->numSkins) {
        OutputDebugString("s3dAttachSkinToHierarchicalSprite: Unable to allocate new attached skin list\n");
        return 0;
    }
    return sprite->skins[index];
}
