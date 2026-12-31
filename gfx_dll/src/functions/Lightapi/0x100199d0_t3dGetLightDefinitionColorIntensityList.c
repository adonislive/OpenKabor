/* 0x100199d0 t3dGetLightDefinitionColorIntensityList: copies the colors of all frames of a definition to colors; when it has none, its
   intensities as red, green and blue alike. Gives 0. */
#include "Lightapi.h"

int __cdecl t3dGetLightDefinitionColorIntensityList(T3D_LIGHTDEFINITION* definition, T3D_COLOR* colors)   /* 0x100199d0 */
{
    unsigned int i;
    float value;

    if (definition->colors) {
        memcpy(colors, definition->colors, definition->numFrames * sizeof(T3D_COLOR));
    } else if (definition->numFrames == 1) {
        value = definition->intensity.value;
        colors->red = value;
        colors->green = value;
        colors->blue = value;
    } else {
        for (i = 0; i < definition->numFrames; i++) {
            value = definition->intensity.list[i];
            colors[i].red = value;
            colors[i].green = value;
            colors[i].blue = value;
        }
    }
    return 0;
}
