/* 0x10019a50 t3dSetLightDefinitionColorIntensityList: sets the colors of all frames of a definition; 0 frees the ones it has. Gives 0.
   The DLL's own mistake: after that the definition still points to the freed colors, and t3dUndefineLight 0x10019880 frees them a second
   time. It doesn't come in the game: eqgame and the readers of world files always pass colors. */
#include "Lightapi.h"

int __cdecl t3dSetLightDefinitionColorIntensityList(T3D_LIGHTDEFINITION* definition, T3D_COLOR* colors)   /* 0x10019a50 */
{
    if (colors) {
        if (!definition->colors) {
            definition->colors = (T3D_COLOR*)t3dAllocateMemory(definition->numFrames * sizeof(T3D_COLOR));
            if (!definition->colors)
                return -49858;
        }
        memcpy(definition->colors, colors, definition->numFrames * sizeof(T3D_COLOR));
    } else {
        if (definition->colors)
            t3dFreeMemory(definition->colors);
    }
    return 0;
}
