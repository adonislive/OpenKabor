/* 0x10019000 t3dSetCurrentDagFrameTransformation: sets the frame that a part shows: its size, its turn (512 to the circle) and its
   place, as seen from the part it hangs on. It lasts only for a dynamic part (t3dSetDagDynamic 0x10018da0); any other takes its frame
   from its track again when the sprite is next updated (_t3dHierarchicalSpriteUpdate 0x10016690). */
#include "Hsprite.h"

void __cdecl t3dSetCurrentDagFrameTransformation(T3D_DAG* dag, float scale, float heading, float pitch, float roll,
                                                 const T3D_XYZ* position)   /* 0x10019000 */
{
    t3dEulerToQuaternion(pitch, roll, heading, &dag->frameTransform.rotation);
    dag->frameTransform.scale = scale;
    dag->frameTransform.position = *position;
}
