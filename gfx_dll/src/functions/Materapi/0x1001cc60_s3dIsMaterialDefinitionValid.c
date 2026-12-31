/* 0x1001cc60 s3dIsMaterialDefinitionValid: 0 for a material (type 0x45), else -49858. */
#include "Materapi.h"

int __cdecl s3dIsMaterialDefinitionValid(MaterialDefinition* material)   /* 0x1001cc60 */
{
    int result = 0;

    if (material->type != 0x45)
        result = -49858;
    return result;
}
