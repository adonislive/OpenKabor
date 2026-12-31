/* 0x1002e1e0 _t3dParseBinaryPolyhedronInst: fragment type 0x18, a polyhedron; its tag is not used. Gives the polyhedron from t3dCreatePolyhedron
   0x1001ed80, 0 when that gives none. */
#include "WorldFile.h"

typedef struct BinaryPolyhedronInst {
    int tag;                            /* not used here */
    int definition;                     /* 0x04 */
    unsigned int flags;                 /* 0x08: 1: scale is there */
    float scale;                        /* 0x0C */
} BinaryPolyhedronInst;

T3D_OBJECT* __cdecl t3dCreatePolyhedron(T3D_WORLD* world, void* definition);                  /* 0x1001ed80 */
int __cdecl t3dSetPolyhedronScaleFactor(T3D_OBJECT* polyhedron, float scale);   /* 0x10021af0 */

T3D_OBJECT* __cdecl _t3dParseBinaryPolyhedronInst(T3D_BINARYLOADCONTEXT* file)   /* 0x1002e1e0 */
{
    BinaryPolyhedronInst* fragment = (BinaryPolyhedronInst*)file->fragment;
    void* definition = getReference(file, fragment->definition);
    T3D_OBJECT* polyhedron = t3dCreatePolyhedron(file->world, definition);

    if (polyhedron) {
        if (fragment->flags & 1) {
            float scale = fragment->scale;
            t3dSetPolyhedronScaleFactor(polyhedron, scale);
        }
        if (file->loadFlags)
            polyhedron->flags |= 0x10;
    }
    return polyhedron;
}
