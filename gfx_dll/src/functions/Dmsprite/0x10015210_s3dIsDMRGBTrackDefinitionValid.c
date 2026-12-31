/* 0x10015210 s3dIsDMRGBTrackDefinitionValid: 0 for a DM RGB track definition (type 0x4e), else -49858. It tests for a null pointer but
   reads the type all the same, so a null pointer crashes: the DLL's own mistake. */
#include "Dmsprite.h"

int __cdecl s3dIsDMRGBTrackDefinitionValid(DMRGBTrackDefinition* definition)   /* 0x10015210 */
{
    int result = 0;

    if (!definition)
        result = -49858;
    if (definition->type != 0x4e)
        result = -49858;
    return result;
}
