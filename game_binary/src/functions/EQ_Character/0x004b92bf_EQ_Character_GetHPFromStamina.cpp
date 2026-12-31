// 0x004b92bf EQ_Character_GetHPFromStamina
// MMOBUGS's list names it (EQClasses.cpp:3871, the same signature); ours was CalculateStaminaHPBonus. It returns Sta 0x004bb127,
// halved above 255, times the value, over 300. Caller: Max_HP 0x004b92ec.
#include "EQ_Character.h"
// 0x004b92bf
int EQ_Character::GetHPFromStamina(int baseHPValue)
{
    int sta = (int)((short)Sta());
    if (sta > 255)
        sta = 255 + (sta - 255) / 2;
    return sta * baseHPValue / 300;
}
