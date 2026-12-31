/* 0x1004bf60 s3dSetDMSkinSpriteDAGObjectToWorldTransform (named as in the PPC client, copyAndTransformLightingData here before): the
   matrix that takes a point of a DM sprite hung on a dag into the world (s3dTransformDMSkinSpriteToWorldSpace 0x1004b540): the dag's
   axes, and the sprite's center offset turned by them plus the dag's place. The render context is not used.
   s3dSetDMSkinSpriteDAGObjectToWorldTransform2 0x1004c010 makes the same matrix. */
// COMPILE_FLAGS: /O2
#include "PaintDMs.h"
extern "C" {
#include "Dmsprite.h"
#include "Hsprite.h"
}

extern "C" void s3dSetDMSkinSpriteDAGObjectToWorldTransform(S3D_DMSPRITEINSTANCE* sprite, T3D_DAG* dag, T3D_RENDERCONTEXT* context, float* matrix)
{
    float (*m)[3];
    float x, y, z;

    m = dag->objectToWorld;
    matrix[0] = m[0][0];
    matrix[1] = m[0][1];
    matrix[2] = m[0][2];
    matrix[3] = m[1][0];
    matrix[4] = m[1][1];
    matrix[5] = m[1][2];
    matrix[6] = m[2][0];
    matrix[7] = m[2][1];
    matrix[8] = m[2][2];
    x = m[0][0] * sprite->centerOffset.x + sprite->centerOffset.y * m[1][0] +
        sprite->centerOffset.z * m[2][0] + dag->position.x;
    y = sprite->centerOffset.x * m[0][1] + sprite->centerOffset.y * m[1][1] +
        sprite->centerOffset.z * m[2][1] + dag->position.y;
    z = sprite->centerOffset.x * m[0][2] + sprite->centerOffset.y * m[1][2] +
        sprite->centerOffset.z * m[2][2] + dag->position.z;
    matrix[9] = x;
    matrix[10] = y;
    matrix[11] = z;
}
