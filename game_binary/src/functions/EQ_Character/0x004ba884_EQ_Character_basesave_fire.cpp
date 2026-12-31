// 0x004ba884 EQ_Character_basesave_fire
#include "EQ_Character.h"
#include "EQPlayer.h"
// 0x004ba884
int EQ_Character::basesave_fire()
{
    int result = 25;
    if (Race == RACE_TROLL)
        result = 5;
    if (Race == RACE_IKSAR)
        result += 5;
    if (SpawnInfo && SpawnInfo->Type == 1 && Level > 24)
        result += 10;
    return result;
}
