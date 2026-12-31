/* 0x10011aa0 t3dGetCompositeSpriteDefinitionTransformation: how one component (from 0) of a composite sprite definition stands in one
   frame (from 0): its size (1: as the 3D sprite is), its turn (512 to the circle) and its place in the whole. Gives 1, or -49858 when
   there is no such component or frame, or when its matrix has only zeros in the first row. */
#include "Csprite.h"

int __cdecl t3dGetCompositeSpriteDefinitionTransformation(CompositeSpriteDefinition* definition, unsigned int index,
    unsigned int frame, float* scale, float* heading, float* pitch, float* roll, T3D_XYZ* place)   /* 0x10011aa0 */
{
    FrameTrans* transform;
    float turn[3][3];
    float size;
    int result;

    if (index >= definition->numComponents || frame >= definition->numFrames)
        return -49858;
    transform = &definition->transforms[frame * definition->numComponents + index];
    size = t3dFloatInvSqrt(transform->inverseScaleSquared);
    *scale = size;
    size *= transform->inverseScaleSquared;
    turn[0][0] = size * transform->matrix[0][0];
    turn[0][1] = size * transform->matrix[0][1];
    turn[0][2] = size * transform->matrix[0][2];
    turn[1][0] = size * transform->matrix[1][0];
    turn[1][1] = size * transform->matrix[1][1];
    turn[1][2] = size * transform->matrix[1][2];
    turn[2][0] = size * transform->matrix[2][0];
    turn[2][1] = size * transform->matrix[2][1];
    turn[2][2] = size * transform->matrix[2][2];
    result = t3dCalculateHeadingPitchRollFromCoefficients(turn, heading, pitch, roll);
    if (result < 0)
        return -49858;
    place->x = transform->position.x;
    place->y = transform->position.y;
    place->z = transform->position.z;
    return result;
}
