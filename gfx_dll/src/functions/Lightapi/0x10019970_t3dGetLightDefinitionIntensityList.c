/* 0x10019970 t3dGetLightDefinitionIntensityList: copies the intensities of all frames of a definition to intensities. Gives 0. */
#include "Lightapi.h"

int __cdecl t3dGetLightDefinitionIntensityList(T3D_LIGHTDEFINITION* definition, float* intensities)   /* 0x10019970 */
{
    if (definition->numFrames == 1) {
        *intensities = definition->intensity.value;
    } else {
        memcpy(intensities, definition->intensity.list, definition->numFrames * sizeof(float));
    }
    return 0;
}
