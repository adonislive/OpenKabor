/* 0x100247e0 t3dSetTrackDefinitionTransformation: sets one frame of a definition: its scale, its angles and its place. Gives 0,
   -49858 when there is no such frame. Packed frames hold places of less than 128 and scales of less than 256. */
#include "Track.h"

/* our own cut; as part of the function itself the bytes come out in another order */
static __inline void packRotation(S3D_PFRAMETRANSFORM* to, float pitch, float roll, float heading)
{
    T3D_QUATERNION q;

    t3dEulerToQuaternion(pitch, roll, heading, &q);
    to->rotation[0] = (short)(q.w * 16384.0f);
    to->rotation[1] = (short)(q.x * 16384.0f);
    to->rotation[2] = (short)(q.y * 16384.0f);
    to->rotation[3] = (short)(q.z * 16384.0f);
}

int __cdecl t3dSetTrackDefinitionTransformation(T3D_TRACKDEFINITION* definition, unsigned int frame, float scale, float heading,
                                                float pitch, float roll, T3D_XYZ* center)   /* 0x100247e0 */
{
    if (frame >= (definition->frames ? definition->frames->numFrames : definition->packedFrames->numFrames))
        return -49858;
    if (definition->frames) {
        T3D_FRAMETRANSFORM* to = &definition->frames->frames[frame];

        t3dEulerToQuaternion(pitch, roll, heading, &to->rotation);
        to->scale = scale;
        to->position = *center;
    } else {
        S3D_PFRAMETRANSFORM* to = &definition->packedFrames->frames[frame];

        packRotation(to, pitch, roll, heading);
        to->scale = (unsigned short)(scale * 256.0f);
        to->position[0] = (short)(center->x * 256.0f);
        to->position[1] = (short)(center->y * 256.0f);
        to->position[2] = (short)(center->z * 256.0f);
    }
    return 0;
}
