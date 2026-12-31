// 0x004badff EQ_Character_basesave_poison
#include "EQ_Character.h"
int EQ_Character::basesave_poison()
{
    int result = 15;
    if (Race == RACE_HALFLING || Race == RACE_DWARF)
        result = 20;
    if (Class == CLASS_MONK && Level > 50) {
        result += Level - 50;
    }
    return result;
}
