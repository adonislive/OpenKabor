/* 0x10014b10 s3dGetDMSpriteDMRGBTrack: the sprite's DM RGB track, or 0. The DLL exports the same code as t3dGet3DSpritePalette,
   t3dGetActorDefinitionDefaultInstance, t3dGetSimpleSpriteDefinition and t3dGetTrackDefaultTimeThisFrame too. */
#include "Dmsprite.h"

DMRGBTrack* __cdecl s3dGetDMSpriteDMRGBTrack(S3D_DMSPRITEINSTANCE* sprite)   /* 0x10014b10 */
{
    return sprite->dmRGBTrack;
}
