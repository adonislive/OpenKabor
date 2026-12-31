#include "EQPlayer.h"
#include "EQPMInfo.h"

// 0x004f3898 get_melee_range
// __cdecl, float math, FP ops



#include "EQGfx_Dx8.h"   // t3dGetScaledActorBoundingRadius


// 0x004f3898 get_melee_range
float __cdecl get_melee_range(EQPlayer* attacker, EQPlayer* target)   // 0x004f3898
{
    float attackerRadius;
    float targetRadius;
    float heightDiff;
    float absHeight;
    float combinedRadius;
    float calculatedRange;

    if ((((attacker == 0) || (target == 0)) ||
         (((EQPMInfo*)attacker->ActorInfo) == 0)) || (((EQPMInfo*)target->ActorInfo) == 0)) {
        calculatedRange = 14.0f;   // 0x005e7978
    } else {
        attackerRadius = t3dGetScaledActorBoundingRadius((int)attacker->ActorInfo->ActorInstance);   // 0x007f9a34
        targetRadius = t3dGetScaledActorBoundingRadius((int)target->ActorInfo->ActorInstance);   // 0x007f9a34
        heightDiff = attacker->ModelHeightOffset - target->ModelHeightOffset;
        if (heightDiff < 0.0f) {   // 0x005e6f4c
            absHeight = -heightDiff;
        } else {
            absHeight = heightDiff;
        }
        combinedRadius = (targetRadius + attackerRadius) * 0.75f;   // 0x005e8c90
        if (combinedRadius < 14.0f) combinedRadius = 14.0f;   // 0x005e7978
        calculatedRange = absHeight;
        calculatedRange += combinedRadius;
        calculatedRange += 2.0f;   // 0x005e84e0
        if (calculatedRange > 75.0f) calculatedRange = 75.0f;   // 0x005e8cb0
    }
    return calculatedRange;
}
