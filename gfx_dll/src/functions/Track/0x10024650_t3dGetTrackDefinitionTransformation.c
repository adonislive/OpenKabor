/* 0x10024650 t3dGetTrackDefinitionTransformation: one frame of a definition: its scale, its angles and its place. Gives 0, -49858
   when there is no such frame. */
#include "Track.h"

int __cdecl t3dGetTrackDefinitionTransformation(T3D_TRACKDEFINITION* definition, unsigned int frame, float* scale, float* heading,
                                                float* pitch, float* roll, T3D_XYZ* center)   /* 0x10024650 */
{
    T3D_QUATERNION q;
    T3D_XYZ v;
    float s;

    if (frame >= (definition->frames ? definition->frames->numFrames : definition->packedFrames->numFrames))
        return -49858;
    if (definition->frames) {
        q = definition->frames->frames[frame].rotation;
        s = definition->frames->frames[frame].scale;
        v = definition->frames->frames[frame].position;
    } else {
        q.w = definition->packedFrames->frames[frame].rotation[0] * (1.0f / 16384.0f);
        q.x = definition->packedFrames->frames[frame].rotation[1] * (1.0f / 16384.0f);
        q.y = definition->packedFrames->frames[frame].rotation[2] * (1.0f / 16384.0f);
        q.z = definition->packedFrames->frames[frame].rotation[3] * (1.0f / 16384.0f);
        s = definition->packedFrames->frames[frame].scale * (1.0f / 256.0f);
        v.x = definition->packedFrames->frames[frame].position[0] * (1.0f / 256.0f);
        v.y = definition->packedFrames->frames[frame].position[1] * (1.0f / 256.0f);
        v.z = definition->packedFrames->frames[frame].position[2] * (1.0f / 256.0f);
    }
    t3dQuaternionToEuler(&q, pitch, roll, heading);
    *scale = s;
    *center = v;
    return 0;
}
