/* 0x10014c00 s3dIsDMTrackDefinitionValid: 0 for a DM track definition (type 0x49), else -49858. It tests for a null pointer but reads
   the type all the same, so a null pointer crashes: the DLL's own mistake. */
#include "Dmsprite.h"

int __cdecl s3dIsDMTrackDefinitionValid(DMTrackDefinition* definition)   /* 0x10014c00 */
{
    int result = 0;

    if (!definition)
        result = -49858;
    if (definition->type != 0x49)
        result = -49858;
    return result;
}
