/* 0x10012d80 s3dIsDMSpriteDefinitionValid: 0 for a mesh definition (type 0x47), else -49858. It tests for a null pointer but reads the
   type all the same, so a null pointer crashes: the DLL's own mistake. */
#include "Dmsprite.h"

int __cdecl s3dIsDMSpriteDefinitionValid(S3D_DMSPRITEDEFINITION* definition)   /* 0x10012d80 */
{
    int result = 0;

    if (!definition)
        result = -49858;
    if (definition->type != 0x47)
        result = -49858;
    return result;
}
