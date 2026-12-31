// 0x004b912f EQ_Character_Cur_HP
#include "EQ_Character.h"
#include "EQPlayer.h"
int EQ_Character::Cur_HP(int updateFlag)
{
    int baseHP = GetHPFromItems();   // 0x004b917d
    int curHP = (int)CurHPWithoutItems + baseHP;
    if (SpawnInfo)
        SpawnInfo->HpCurrent = curHP;
    int maxHP = Max_HP(updateFlag);
    if (curHP > maxHP)
        ResetCur_HP(updateFlag);   // 0x004b910b
    if (curHP > 32767)
        curHP = 32767;
    return curHP;
}
