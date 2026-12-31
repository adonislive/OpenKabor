/* 0x10019c80 t3dGetLightCurrentColorIntensity: copies the color of the frame a light shows to color; when its definition has no colors, the
   intensity as red, green and blue alike. Gives 0. */
#include "Lightapi.h"

int __cdecl t3dGetLightCurrentColorIntensity(T3D_LIGHTINSTANCE* light, T3D_COLOR* color)   /* 0x10019c80 */
{
    T3D_LIGHTDEFINITION* definition = light->definition;
    float value;

    if (definition->colors) {
        *color = definition->colors[light->currentFrame];
    } else if (definition->numFrames == 1) {
        value = definition->intensity.value;
        color->red = value;
        color->green = value;
        color->blue = value;
    } else {
        value = definition->intensity.list[light->currentFrame];
        color->red = value;
        color->green = value;
        color->blue = value;
    }
    return 0;
}
