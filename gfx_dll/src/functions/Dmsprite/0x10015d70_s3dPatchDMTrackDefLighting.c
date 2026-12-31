/* 0x10015d70 s3dPatchDMTrackDefLighting: gives the first frame of a DM RGB track definition new colors, as many as a frame has. Gives 0. */
#include "Dmsprite.h"

int __cdecl s3dPatchDMTrackDefLighting(DMRGBTrackDefinition* definition, unsigned int* colors)   /* 0x10015d70 */
{
    unsigned int i;
    unsigned int* to = definition->frames[0];
    unsigned int* from = colors;

    for (i = 0; i < definition->numDeformationsPerFrame; i++)
        *to++ = *from++;
    return 0;
}
