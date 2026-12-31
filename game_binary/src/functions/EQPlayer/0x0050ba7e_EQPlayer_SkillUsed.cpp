// 0x0050ba7e EQPlayer_SkillUsed
#include "EQPlayer.h"
#include "EQ_Character.h"   // the constants this file now names
unsigned char EQPlayer::SkillUsed(unsigned char skillID)   // 0x0050ba7e
{
    switch ((int)skillID) {
    case SKILL_1H_BLUNT: return 1;
    case SKILL_1H_SLASHING: return 3;
    case SKILL_2H_BLUNT:
    case SKILL_PICK_LOCK: return 0x24;
    case SKILL_2H_SLASHING: return 0;
    case SKILL_ABJURATION: return 2;
    case SKILL_ARCHERY:
    case SKILL_DODGE: return 0x33;
    case SKILL_BIND_WOUND: return (char)0xe7;
    case SKILL_BASH: return 0xf;
    case SKILL_ALTERATION:
    case SKILL_APPLY_POISON:
    case SKILL_FORAGE:
    case SKILL_DISARM_TRAPS:
    case SKILL_HAND_TO_HAND: return 7;
    default: return 0x1c;
    }
}
