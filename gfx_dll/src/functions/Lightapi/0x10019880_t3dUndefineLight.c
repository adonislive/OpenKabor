/* 0x10019880 t3dUndefineLight: frees a definition and its default instance when nothing else uses them, and gives 0; else gives -49858.
   When t3dSetLightDefinitionColorIntensityList 0x10019a50 was given 0 before, it frees the colors a second time: the DLL's own mistake,
   made there. */
#include "Lightapi.h"

int __cdecl t3dUndefineLight(T3D_WORLD* world, T3D_LIGHTDEFINITION* definition)   /* 0x10019880 */
{
    T3D_LIGHTINSTANCE* light = definition->defaultInstance;
    int result;

    if (definition->shareCount == 1 && light->shareCount == 1) {
        if (light->flags & 1)
            t3dRemoveEntryFromDictionary(world, light->tag);
        _t3dRemoveItemFromList(world, light);
        if (light->tag)
            t3dFreeMemory(light->tag);
        t3dFreeMemory(light);
        if (definition->flags & 1)
            t3dRemoveEntryFromDictionary(world, definition->tag);
        result = _t3dRemoveItemFromList(world, definition);
        if (definition->numFrames != 1)
            t3dFreeMemory(definition->intensity.list);
        if (definition->colors)
            t3dFreeMemory(definition->colors);
        if (definition->tag)
            t3dFreeMemory(definition->tag);
        t3dFreeMemory(definition);
        return result;
    }
    return -49858;
}
