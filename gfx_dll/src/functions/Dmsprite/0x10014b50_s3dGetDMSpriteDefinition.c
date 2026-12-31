/* 0x10014b50 s3dGetDMSpriteDefinition: the mesh definition the sprite belongs to. The DLL exports the same code as
   t3dGetCameraImageBufferPtr and t3dGetHierarchicalSpriteUserFrameControl too. */
#include "Dmsprite.h"

S3D_DMSPRITEDEFINITION* __cdecl s3dGetDMSpriteDefinition(S3D_DMSPRITEINSTANCE* sprite)   /* 0x10014b50 */
{
    return sprite->definition;
}
