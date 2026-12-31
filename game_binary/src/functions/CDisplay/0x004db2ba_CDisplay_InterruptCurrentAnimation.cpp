#include "EQPlayer.h"
#include "EQPMInfo.h"
// 0x004db2ba CDisplay_InterruptCurrentAnimation
// Mac (__ZN8CDisplay25InterruptCurrentAnimationEP8EQPlayerii) and PPC (InterruptCurrentAnimation__8CDisplayFP8EQPlayerii) name it;
// ours was isKeyEventValid. Given the player, a new animation and a priority, it decides whether the current animation
// gives way.
// member function, ECX=this (kept in EBX), 3 stack params, RET 0xc
// IF/ELSE (LegalPlayerRace shape): cluster1 THEN=return1 anchors mid; check2 is ELSE,
// its return1's backward-cross-jump to the THEN anchor. 3 return1 -> no cache.



#include "CDisplay.h"

int CDisplay::InterruptCurrentAnimation(EQPlayer* entity, int animationId, int priority)
{
    if (priority != 0 &&
        (priority > 1 || animationId == 0x4a || animationId == 0x4e || IsIdleAnimation(animationId)))   // 0x004d92e3
    {
        return 1;
    }
    else
    {
        if (animationId == 0x4a || animationId == 0x4e)
            return 0;
        if (animationId == 0x10 || animationId == 0x21 || animationId == 0x2c)
            return 1;
        if (IsStandAnimation(animationId) &&   // 0x004d92c2
            IsIdleAnimation(entity->ActorInfo->Animation))   // 0x004d92e3
            return 0;
        if (priority == 0 && entity->ActorInfo->Animation < 0x4f)
            return 0;
        {
            int v = entity->ActorInfo->Animation;
            if (v == animationId)
                return 0;
            if (v >= 0x4f || AnimationIsKeyEvent[v] != 0)
                return 1;
        }
        return 0;
    }
}
