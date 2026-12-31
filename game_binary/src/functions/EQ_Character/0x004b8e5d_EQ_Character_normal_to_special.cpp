// 0x004b8e5d EQ_Character_normal_to_special
#include "EQ_Character.h"
// 0x004b8e5d
int __cdecl EQ_Character::normal_to_special(int skillType)
{
    switch (skillType) {
        case SKILL_ABJURATION: return SKILL_SPECIALIZE_ABJURE;
        case SKILL_ALTERATION: return SKILL_SPECIALIZE_ALTERATION;
        case SKILL_CONJURATION: return SKILL_SPECIALIZE_CONJURATION;
        case SKILL_DIVINATION: return SKILL_SPECIALIZE_DIVINATION;
        case SKILL_EVOCATION: return SKILL_SPECIALIZE_EVOCATION;
    }
    return 0;
}
