/* 0x1007cf10 t3dEulerToQuaternion: the turn by three angles (512 to the circle) as a quaternion: first roll around the x axis, then
   pitch around the y axis, then heading around the z axis. A pitch above 0 lifts the x axis towards z. For no turn at all w is -1, which
   stands for the same as 1. */
#include "Quatern.h"

void t3dEulerToQuaternion(float pitch, float roll, float heading, T3D_QUATERNION* to)
{
    float sp, cp, sr, cr, sh, ch;

    pitch = (512.0f - pitch) * 0.5f;
    sp = t3dFloatSine(pitch);
    cp = t3dFloatCosine(pitch);
    roll = roll * 0.5f;
    sr = t3dFloatSine(roll);
    cr = t3dFloatCosine(roll);
    heading = heading * 0.5f;
    sh = t3dFloatSine(heading);
    ch = t3dFloatCosine(heading);
    to->w = ch * cr * cp + sh * sr * sp;
    to->x = ch * sr * cp - sh * cr * sp;
    to->y = ch * cr * sp + sh * sr * cp;
    to->z = sh * cr * cp - ch * sr * sp;
}
