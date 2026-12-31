/* 0x10018d90 t3dSetHierarchicalSpriteUserFrameControl: sets whether the caller controls the frames of a hierarchical sprite (not 0):
   then its parts do not move on with the time, except while they fade to another track. Gives 0. The DLL exports the same code as
   t3dSetWorldKeepTexturePalettes too. */
#include "Hsprite.h"

int __cdecl t3dSetHierarchicalSpriteUserFrameControl(T3D_HIERARCHICALSPRITEINSTANCE* sprite, int control)   /* 0x10018d90 */
{
    sprite->userFrameControl = control;
    return 0;
}
