/* 0x10018ad0 s3dGetNumSkinsAttachedToHierarchicalSprite: how many skins a hierarchical sprite has. */
#include "Hsprite.h"

unsigned int __cdecl s3dGetNumSkinsAttachedToHierarchicalSprite(T3D_HIERARCHICALSPRITEINSTANCE* sprite)   /* 0x10018ad0 */
{
    return sprite->numSkins;
}
