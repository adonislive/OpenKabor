/* 0x10018fb0 t3dGetCurrentDagFrameTransform: the frame that a part shows: its size, with that of the parts above it in it, and its turn
   (512 to the circle) and place as seen from the part it hangs on. */
#include "Hsprite.h"

void __cdecl t3dGetCurrentDagFrameTransform(T3D_DAG* dag, float* scale, float* heading, float* pitch, float* roll, T3D_XYZ* position)   /* 0x10018fb0 */
{
    t3dQuaternionToEuler(&dag->frameTransform.rotation, pitch, roll, heading);
    *position = dag->frameTransform.position;
    *scale = dag->frameTransform.scale;
}
