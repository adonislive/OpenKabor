/* 0x1004c010 s3dSetDMSkinSpriteDAGObjectToWorldTransform2 (named as in the PPC client, calculateTransformationMatrix_1004c010 here
   before): the matrix that takes a point of a DM sprite hung on a dag into the world (s3dTransformDMSkinSpriteToWorldSpace2
   0x1004b5f0): the dag's axes, and the sprite's center offset turned by them plus the dag's place. The render context is not used. */
// COMPILE_FLAGS: /O2
#include "PaintDMs.h"
extern "C" {
#include "Dmsprite.h"
#include "Hsprite.h"
}

extern "C" void s3dSetDMSkinSpriteDAGObjectToWorldTransform2(S3D_DMSPRITEINSTANCE* sprite, T3D_DAG* dag, T3D_RENDERCONTEXT* context,
                                                       float* matrix)
{
    float x, y, z;

    x = dag->objectToWorld[0][0];
    y = dag->objectToWorld[0][1];
    z = dag->objectToWorld[0][2];
    matrix[0] = x;
    matrix[1] = y;
    matrix[2] = z;
    x = dag->objectToWorld[1][0];
    y = dag->objectToWorld[1][1];
    z = dag->objectToWorld[1][2];
    matrix[3] = x;
    matrix[4] = y;
    matrix[5] = z;
    x = dag->objectToWorld[2][0];
    y = dag->objectToWorld[2][1];
    z = dag->objectToWorld[2][2];
    matrix[6] = x;
    matrix[7] = y;
    matrix[8] = z;
    x = sprite->centerOffset.x * dag->objectToWorld[0][0] + sprite->centerOffset.y * dag->objectToWorld[1][0] +
        sprite->centerOffset.z * dag->objectToWorld[2][0] + dag->position.x;
    y = sprite->centerOffset.x * dag->objectToWorld[0][1] + sprite->centerOffset.y * dag->objectToWorld[1][1] +
        sprite->centerOffset.z * dag->objectToWorld[2][1] + dag->position.y;
    z = sprite->centerOffset.x * dag->objectToWorld[0][2] + sprite->centerOffset.y * dag->objectToWorld[1][2] +
        sprite->centerOffset.z * dag->objectToWorld[2][2] + dag->position.z;
    matrix[9] = x;
    matrix[10] = y;
    matrix[11] = z;
}
