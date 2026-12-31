#include "EQ_Character.h"   // the constants this file now names
// 0x004f29e9 GetAnimNum
// Mac (__Z10GetAnimNumiiiPf) and PPC (GetAnimNum__FiiiPf) name it as our code does; the label said GetAnimationIdForAttack.
// pack.cpp class EQ

#pragma optimize("y", off)
int __cdecl GetAnimNum(int skillId, int attackType, int isRangedAttack, float* animationSpeed)   // 0x004f29e9
{
    int result;
    *animationSpeed = 1.0f;
    if (attackType == 9) {
        *animationSpeed = 1.0f;
        result = 0x2c;
        goto exit;
    }
    if (isRangedAttack == 0) {
        switch (skillId) {
            case SKILL_1H_BLUNT:
            case SKILL_1H_SLASHING:
                result = 5; goto exit;
            case SKILL_2H_BLUNT:
                result = 4; goto exit;
            case SKILL_2H_SLASHING:
                result = 3; goto exit;
            case SKILL_BASH:
                result = 7; goto exit;
            case SKILL_DRAGON_PUNCH:
                result = 0x2e; goto exit;
            case SKILL_EAGLE_STRIKE:
                result = 0x2f; goto exit;
            case SKILL_FLYING_KICK:
                result = 0x2d; goto exit;
            case SKILL_HAND_TO_HAND:
                result = 8; goto exit;
            case SKILL_KICK:
            case SKILL_INTIMIDATION:
                result = 1; goto exit;
            case SKILL_ROUND_KICK:
                result = 0xb; goto exit;
            case SKILL_TIGER_CLAW:
                result = 0x2e; goto exit;
            default:
                return (attackType == 0x23) ? 4 : 2;
        }
    }
    switch (attackType) {
        case 0x11:
        case 0x1b:
            result = 9; goto exit;
        case 0x1c:
            result = 0xa; goto exit;
        default:
            result = 5;
    }
exit:
    return result;
}
