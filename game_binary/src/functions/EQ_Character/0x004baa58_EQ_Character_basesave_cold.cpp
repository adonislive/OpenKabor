// 0x004baa58 EQ_Character_basesave_cold
#include "EQ_Character.h"
#include "EQPlayer.h"
// 0x004baa58
int EQ_Character::basesave_cold()
{
    int result = 25;
    if (Race == RACE_BARBARIAN)
        result = 35;
    if (Race == RACE_IKSAR)
        result -= 10;
    if (SpawnInfo && SpawnInfo->Type == 1 && Level > 24)
        result += 10;
    return result;
}
