/* 0x100199a0 t3dSetLightDefinitionIntensityList: sets the intensities of all frames of a definition. Gives 0. */
#include "Lightapi.h"

int __cdecl t3dSetLightDefinitionIntensityList(T3D_LIGHTDEFINITION* definition, float* intensities)   /* 0x100199a0 */
{
    if (definition->numFrames == 1) {
        definition->intensity.value = *intensities;
    } else {
        memcpy(definition->intensity.list, intensities, definition->numFrames * sizeof(float));
    }
    return 0;
}
