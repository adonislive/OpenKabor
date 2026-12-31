/* 0x10011b90 t3dSetCompositeSpriteDefinitionTransformation: sets how one component (from 0) of a composite sprite definition stands in
   one frame (from 0): its size (1: as the 3D sprite is, not 0), its turn (512 to the circle) and its place in the whole. It holds for
   every sprite of the definition. Gives 1, or -49858 when there is no such component or frame. */
#include "Csprite.h"

int __cdecl t3dSetCompositeSpriteDefinitionTransformation(CompositeSpriteDefinition* definition, unsigned int index,
    unsigned int frame, float scale, float heading, float pitch, float roll, const T3D_XYZ* place)   /* 0x10011b90 */
{
    FrameTrans* transform;
    int result;

    if (index >= definition->numComponents || frame >= definition->numFrames)
        return -49858;
    transform = &definition->transforms[frame * definition->numComponents + index];
    result = t3dCalculateCoefficientsFromHeadingPitchRoll(heading, pitch, roll, transform->matrix);
    if (result < 0)
        return -49858;
    transform->matrix[0][0] *= scale;
    transform->matrix[0][1] *= scale;
    transform->matrix[0][2] *= scale;
    transform->matrix[1][0] *= scale;
    transform->matrix[1][1] *= scale;
    transform->matrix[1][2] *= scale;
    transform->matrix[2][0] *= scale;
    transform->matrix[2][1] *= scale;
    transform->matrix[2][2] *= scale;
    transform->position.x = place->x;
    transform->position.y = place->y;
    transform->position.z = place->z;
    transform->inverseScaleSquared = 1.0f / (scale * scale);
    return result;
}
