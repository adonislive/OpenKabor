// VR: F10's redundant same-type cast in its DOCUMENTED position -- wrapping the FP EXPRESSION.
// V8 already tried a `(float)` cast but put it on the temp REFERENCE at the store
// (`checkX = (float)rx;`), where it folds.  fpu_rules F10 / memory identity_cast_is_a_real_il_node
// specify the other placement: the cast wraps the whole float expression --
// `(float)(floatExpr * floatMember)` -- and THAT emits a conversion node which makes the deferred
// FSTP eligible as a latency filler one slot sooner, at zero byte cost.
// One slot sooner is exactly what is missing:
//   V2       : lea / push ebx / fstp [ebx] / push [esi+4] / fadd / fstp
//   ORIGINAL : lea / fstp [ebx] / push ebx / fadd / push [esi+4] / fstp
// This is the same class of edit as the named temp (the only +1 lever measured so far), applied at
// the position F10 actually names.
#include "CDisplay.h"
#include "EQGfx_Dx8.h"   // t3dFloatFastCosine, t3dFloatFastSine

#include "EQPlayer.h"

// 0x004b3d3b
int CDisplay::GetEnvironment(EQPlayer* p)
{
    float cosDist = (float)(t3dFloatFastCosine(p->Heading) * p->ModelHeightOffset);   // 0x007f9990
    float sinDist = (float)(t3dFloatFastSine(p->Heading) * p->ModelHeightOffset);   // 0x007f9994
    register float rx = cosDist + p->Y;
    CameraY = rx;
    CameraX = sinDist + p->X;
    CameraZ = p->Z - 1.0f;   // 0x005e780c
    unsigned char env = 0;
    if (_imp__t3dGetRegionFromWorldAndXYZ(World, &CameraY) != 0)   // 0x007f9a2c
        env = GetEnvironment(CameraY, CameraX, CameraZ, 0);
    if (env == 0)
        return 1;
    return 0;
}
