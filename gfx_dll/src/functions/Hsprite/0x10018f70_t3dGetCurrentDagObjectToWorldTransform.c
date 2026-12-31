/* 0x10018f70 t3dGetCurrentDagObjectToWorldTransform: copies the three axes of a part, with its size in them, to `axes` and its place to
   `position`: both in the world, as they were when the sprite was last drawn or t3dHierarchicalSpriteUpdateAllTransformations 0x10044790
   called. */
#include "Hsprite.h"

void __cdecl t3dGetCurrentDagObjectToWorldTransform(T3D_DAG* dag, float axes[3][3], T3D_XYZ* position)   /* 0x10018f70 */
{
    memcpy(axes, dag->objectToWorld, sizeof(dag->objectToWorld));
    position->x = dag->position.x;
    position->y = dag->position.y;
    position->z = dag->position.z;
}
