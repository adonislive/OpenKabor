/* 0x10014670 s3dIsDMSpriteValid: 0 for a DM sprite (type 0x48) with a definition, else -49858. It tests for a null pointer but reads the
   type all the same, so a null pointer crashes: the DLL's own mistake. */
#include "Dmsprite.h"

int __cdecl s3dIsDMSpriteValid(S3D_DMSPRITEINSTANCE* sprite)   /* 0x10014670 */
{
    int result = 0;

    if (!sprite)
        result = -49858;
    if (sprite->type != 0x48)
        result = -49858;
    if (!sprite->definition)
        result = -49858;
    return result;
}
