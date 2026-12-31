/* 0x10011c70 s3dGetDMSpriteDMTrack: its DM track. t3dGetCompositeSpriteDefinitionDefaultInstance has the same code; the linker kept one copy. */
#include "Dmsprite.h"

DMTrack* __cdecl s3dGetDMSpriteDMTrack(S3D_DMSPRITEINSTANCE* sprite)   /* 0x10011c70 */
{
    return sprite->dmTrack;
}
