/* 0x1000d200 t3dGetPolyhedronScaleFactor: a polyhedron's own scale. t3dGetActorWorldY has the same code; the linker kept one copy. */
#include "Polyhdrn.h"

float __cdecl t3dGetPolyhedronScaleFactor(T3D_POLYHEDRONINSTANCE* polyhedron)   /* 0x1000d200 */
{
    return polyhedron->scaleFactor;
}
