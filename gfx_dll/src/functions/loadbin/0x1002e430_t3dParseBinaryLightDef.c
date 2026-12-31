/* 0x1002e430 _t3dParseBinaryLightDef: fragment type 0x1B, a light's definition. Without frames, or when something else has its tag, there
   is none, but its colors (flag 0x10) are still set, through a NULL pointer: the DLL's own mistake. Gives the
   definition from t3dDefineLight 0x10019670, 0 when that gives none. */
#include "WorldFile.h"
#include "Lightapi.h"

typedef struct BinaryLightDef {
    int tag;
    unsigned int flags;                 /* 0x04: 1, 2, 0x10: what is in data; 8: it skips frames when it is late */
    unsigned int numFrames;             /* 0x08: how many intensities */
    int data[1];                        /* 0x0C: 1: the current frame, 2: the update interval; the intensities; 0x10: the colors */
} BinaryLightDef;

T3D_LIGHTDEFINITION* __cdecl t3dDefineLight(T3D_WORLD* world, const char* tag, unsigned int count, int* intensities, float current,
    int time, int skip);   /* 0x10019670: current is a whole number there */
int __cdecl t3dSetLightDefinitionColorIntensityList(T3D_LIGHTDEFINITION* definition, int* colors);   /* 0x10019a50 */

T3D_LIGHTDEFINITION* __cdecl _t3dParseBinaryLightDef(T3D_BINARYLOADCONTEXT* file)   /* 0x1002e430 */
{
    BinaryLightDef* fragment = (BinaryLightDef*)file->fragment;
    int* data = fragment->data;
    T3D_LIGHTDEFINITION* definition;
    float currentFrame;                 /* a whole number, only carried as a float, as the bytes ask: its bits arrive unchanged */
    int updateInterval;

    if (fragment->flags & 1)
        currentFrame = *(float*)data++;
    else
        currentFrame = 0;
    if (fragment->flags & 2)
        updateInterval = *data++;
    else
        updateInterval = 1;
    definition = t3dDefineLight(file->world, getFragmentTag(file, fragment->tag), fragment->numFrames, data, currentFrame, updateInterval,
                                (fragment->flags >> 3) & 1);
    if (fragment->flags & 0x10)
        t3dSetLightDefinitionColorIntensityList(definition, data + fragment->numFrames);
    if (definition && file->loadFlags) {
        definition->flags |= 0x10;
        definition->defaultInstance->flags |= 0x10;
    }
    return definition;
}
