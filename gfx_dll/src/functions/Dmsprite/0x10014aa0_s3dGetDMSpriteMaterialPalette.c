/* 0x10014aa0 s3dGetDMSpriteMaterialPalette: its material palette. s3dGetDMRGBTrackNumCycles has the same code; the linker kept one copy. */
#include "Dmsprite.h"

struct S3D_MATERIALPALETTE* __cdecl s3dGetDMSpriteMaterialPalette(S3D_DMSPRITEINSTANCE* sprite)   /* 0x10014aa0 */
{
    return sprite->materialPalette;
}
