/* 0x100133a0 s3dCalcDMSpriteDef2AllocSize: how many bytes to give s3dDefineDMSprite2 0x10013470 for so many points, UVs and so on and for
   the tag. The DLL's own mistake, which does no harm: that is 16 for each face more than it uses. The planes are counted twice, and with
   skin runs, where no planes are made, still once. The last argument (whether there is a DM track) is not used. */
#include "Dmsprite.h"

unsigned int __cdecl s3dCalcDMSpriteDef2AllocSize(const char* tag, unsigned short vertices, unsigned short uvs, unsigned short normals,
                                                  unsigned short colors, unsigned short faces, unsigned short runs,
                                                  unsigned short faceGroups, unsigned short pointGroups, unsigned short steps, int track)   /* 0x100133a0 */
{
    unsigned int size = vertices * sizeof(S3D_PVERTEX2) + sizeof(S3D_DMSPRITEDEFINITION) + sizeof(DMSpriteData2);

    if (vertices || uvs || normals || colors)
        size += 0x10;
    size += faces * sizeof(S3D_DMFACE2);
    if (faces)
        size += 8;
    size += (runs + faces * 4 + faceGroups + pointGroups) * 4 + steps * sizeof(PackedDMSpriteOp);
    if (tag)
        size += strlen(tag) + 1;
    if (steps || runs)
        size += vertices + faces;
    if (!runs)
        size += faces * 16;
    return size;
}
