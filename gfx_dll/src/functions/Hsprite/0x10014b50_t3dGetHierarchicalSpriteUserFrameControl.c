/* 0x10014b50 t3dGetHierarchicalSpriteUserFrameControl: whether the caller controls the frames of a hierarchical sprite (not 0): then its
   parts do not move on with the time, except while they fade to another track. s3dGetDMSpriteDefinition has the same code; the linker
   kept one copy. */
#include "Hsprite.h"

int __cdecl t3dGetHierarchicalSpriteUserFrameControl(T3D_HIERARCHICALSPRITEINSTANCE* sprite)   /* 0x10014b50 */
{
    return sprite->userFrameControl;
}
