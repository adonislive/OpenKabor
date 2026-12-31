/* 0x1002e4e0 _t3dParseBinaryLightInst: fragment type 0x1C, a light. Gives the light from t3dCreateLight 0x10019ae0, 0 when that gives none. */
#include "WorldFile.h"

typedef struct BinaryLightInst {
    int tag;
    int definition;                     /* 0x04 */
} BinaryLightInst;

T3D_OBJECT* __cdecl t3dCreateLight(T3D_WORLD* world, void* definition);   /* 0x10019ae0 */

T3D_OBJECT* __cdecl _t3dParseBinaryLightInst(T3D_BINARYLOADCONTEXT* file)   /* 0x1002e4e0 */
{
    BinaryLightInst* fragment = (BinaryLightInst*)file->fragment;
    void* definition = getReference(file, fragment->definition);
    T3D_OBJECT* light = t3dCreateLight(file->world, definition);

    if (light) {
        setFragmentTag(file, light, fragment->tag);
        if (file->loadFlags)
            light->flags |= 0x10;
    }
    return light;
}
