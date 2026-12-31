/* 0x10019670 t3dDefineLight: a light definition with these intensities, one for each frame, and its default instance, which starts at
   frame current, shows each frame for time (milliseconds), and skips frames when it is late if skip is not 0. With a definition of that
   tag there already, gives that one. 0 when that tag belongs to an object of another type, for no frames, and in a world without a
   dictionary. */
#include "Lightapi.h"

T3D_LIGHTDEFINITION* __cdecl t3dDefineLight(T3D_WORLD* world, const char* tag, unsigned int count, float* intensities,
    unsigned int current, int time, int skip)   /* 0x10019670 */
{
    T3D_LIGHTDEFINITION* definition;
    T3D_LIGHTINSTANCE* light;

    definition = (T3D_LIGHTDEFINITION*)t3dGetPointerFromDictionary(world, tag);
    if (definition) {
        if (definition->type != 0x1c)
            definition = 0;
        goto done;
    }
    if (!count)
        goto done;
    definition = (T3D_LIGHTDEFINITION*)t3dAllocateMemory(sizeof(T3D_LIGHTDEFINITION));
    if (definition) {
        definition->type = 0x1c;
        definition->flags = 0;
        definition->shareCount = 1;
        definition->numFrames = count;
        definition->tag = (char*)t3dAllocateMemory(strlen(tag) + 1);
        if (!definition->tag) {
            t3dFreeMemory(definition);
            definition = 0;
            goto done;
        }
        strcpy(definition->tag, tag);
        if (count == 1) {
            definition->intensity.value = *intensities;
        } else {
            definition->intensity.list = (float*)t3dAllocateMemory(count * sizeof(float));
            if (!definition->intensity.list) {
                t3dFreeMemory(definition->tag);
                t3dFreeMemory(definition);
                definition = 0;
                goto done;
            }
            memcpy(definition->intensity.list, intensities, count * sizeof(float));
        }
        definition->colors = 0;
        if (_t3dAddItemToList(world, definition)) {
            if (count != 1)
                t3dFreeMemory(definition->intensity.list);
            t3dFreeMemory(definition->tag);
            t3dFreeMemory(definition);
            definition = 0;
            goto done;
        }
        if (t3dAddEntryToDictionary(world, definition) < 0) {
            _t3dRemoveItemFromList(world, definition);
            if (count != 1)
                t3dFreeMemory(definition->intensity.list);
            t3dFreeMemory(definition->tag);
            t3dFreeMemory(definition);
            definition = 0;
            goto done;
        }
        light = (T3D_LIGHTINSTANCE*)t3dAllocateMemory(sizeof(T3D_LIGHTINSTANCE));
        if (!light) {
            t3dRemoveEntryFromDictionary(world, tag);
            _t3dRemoveItemFromList(world, definition);
            if (count != 1)
                t3dFreeMemory(definition->intensity.list);
            t3dFreeMemory(definition->tag);
            t3dFreeMemory(definition);
            definition = 0;
            goto done;
        }
        definition->defaultInstance = light;
        light->type = 0x1d;
        light->tag = 0;
        light->flags = 0;
        light->shareCount = 1;
        light->currentFrame = current;
        light->updateInterval = time;
        light->nextUpdateTime = 0;
        light->skipFrames = skip;
        light->definition = definition;
        if (_t3dAddItemToList(world, light)) {
            t3dFreeMemory(light);
            t3dRemoveEntryFromDictionary(world, tag);
            _t3dRemoveItemFromList(world, definition);
            if (count != 1)
                t3dFreeMemory(definition->intensity.list);
            t3dFreeMemory(definition->tag);
            t3dFreeMemory(definition);
            definition = 0;
        }
    }
done:
    return definition;
}
