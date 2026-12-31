// 0x004af646 CDisplay_IsValidTeleport
#include "CDisplay.h"
#include "EQPlayer.h"


#include "EQGfx_Dx8.h"   // t3dFloatFastCosine, t3dFloatFastSine
// 0x004af646
int CDisplay::IsValidTeleport(EQPlayer* entity, float targetY, float targetX, float targetZ, float heading, float distance)
{
    float dist, c, s, nx;
    int environmentType = 0;
    if (entity == 0) goto fail;
    if (GenericSphereColl(entity->Y, entity->X, entity->Z, targetY, targetX, targetZ, (float*)0, (float*)0, (float*)0, 2)) goto fail;   // 0x004b3c45 (the class's own member)
    GetEnvironment(targetY, targetX, targetZ, &environmentType);
    if (environmentType != 0) goto fail;
    dist = distance - 2.0f;   // 0x005e84e0
    c = t3dFloatFastCosine(heading);   // 0x007f9990
    targetY = targetY - (c + c);
    s = t3dFloatFastSine(heading);   // 0x007f9994
    nx = targetX - (s + s);
    while (1) {
        targetX = nx;
        if (dist <= 0.0f)   // 0x005e6f4c
            break;
        GetEnvironment(targetY, targetX, targetZ, &environmentType);
        if (environmentType != 0)
            goto fail;
        dist = dist - 2.0f;   // 0x005e84e0
        c = t3dFloatFastCosine(heading);   // 0x007f9990
        targetY = targetY - (c + c);
        s = t3dFloatFastSine(heading);   // 0x007f9994
        nx = nx - (s + s);
    }
    return 1;
fail:
    return 0;
}
