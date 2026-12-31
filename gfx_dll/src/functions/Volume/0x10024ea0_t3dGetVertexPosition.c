/* 0x10024ea0 t3dGetVertexPosition: copies the place of a vertex to position; what it takes is laid out as a sphere is. Gives 0.
   t3dGetXYZSphereCenter and t3dGetXYZSphylinderBase have the same code; the linker kept one copy. */
#include "Volume.h"

int __cdecl t3dGetVertexPosition(T3D_XYZSPHERE* vertex, T3D_XYZ* position)   /* 0x10024ea0 */
{
    *position = vertex->center;
    return 0;
}
