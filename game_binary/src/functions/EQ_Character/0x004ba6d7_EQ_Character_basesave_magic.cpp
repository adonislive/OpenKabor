// 0x004ba6d7 EQ_Character_basesave_magic
#include "EQ_Character.h"
#include "EQPlayer.h"
// 0x004ba6d7
int EQ_Character::basesave_magic()
{
    int result = 25;
    if (Race == RACE_ERUDITE || Race == RACE_DWARF)
        result = 30;
    if (SpawnInfo && SpawnInfo->Type == 1 && Level > 24)
        result += 10;
    return result;
}
