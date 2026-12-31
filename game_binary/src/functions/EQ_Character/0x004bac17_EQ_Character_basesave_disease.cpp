// 0x004bac17 EQ_Character_basesave_disease
#include "EQ_Character.h"
int EQ_Character::basesave_disease()
{
    int result = 15;
    if (Race == RACE_HALFLING)
        result = 20;
    if (Race == RACE_ERUDITE)
        result = 10;
    if (Class == CLASS_MONK && Level > 50) {
        result += Level - 50;
    }
    return result;
}
