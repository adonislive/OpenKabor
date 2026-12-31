/* 0x1002e390 _t3dParseBinarySphereListInst: fragment type 0x1A, a sphere list. Gives the list from t3dCreateSphereList 0x10021b60, 0 when that gives
   none. */
#include "WorldFile.h"

typedef struct BinarySphereListInst {
    int tag;
    int definition;                     /* 0x04 */
    unsigned int flags;                 /* 0x08: 1: scale is there */
    float scale;                        /* 0x0C */
} BinarySphereListInst;

T3D_OBJECT* __cdecl t3dCreateSphereList(T3D_WORLD* world, void* definition);   /* 0x10021b60 */
int __cdecl t3dSetSphereListScaleFactor(T3D_OBJECT* list, float scale);   /* 0x10021af0 */

T3D_OBJECT* __cdecl _t3dParseBinarySphereListInst(T3D_BINARYLOADCONTEXT* file)   /* 0x1002e390 */
{
    BinarySphereListInst* fragment = (BinarySphereListInst*)file->fragment;
    void* definition = getReference(file, fragment->definition);
    T3D_OBJECT* list = t3dCreateSphereList(file->world, definition);

    if (list) {
        setFragmentTag(file, list, fragment->tag);
        if (fragment->flags & 1) {
            float scale = fragment->scale;
            t3dSetSphereListScaleFactor(list, scale);
        }
        if (file->loadFlags)
            list->flags |= 0x10;
    }
    return list;
}
