// 0x004b910b EQ_Character_ResetCur_HP
// MMOBUGS's list, Mac (__ZN12EQ_Character11ResetCur_HPEi) and PPC name it, the same signature; ours was
// SetBaseHPToMaxHPDifference. It sets CurHPWithoutItems to Max_HP 0x004b92ec less the HP from the worn items.
#include "EQ_Character.h"
void EQ_Character::ResetCur_HP(int levelIndex)
{
    int baseHP = GetHPFromItems();   // 0x004b917d
    int maxHP = Max_HP(levelIndex);
    CurHPWithoutItems = (short)(maxHP - baseHP);
}
