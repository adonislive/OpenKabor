#include "EQMisc.h"


#include "EQ_Character.h"
#include "AltAdvManager.h"
// 0x004bdb36 EQ_Character_CanDoubleAttack
// MMOBUGS's list (EQClasses.cpp:4075), Mac (__ZN12EQ_Character15CanDoubleAttackEP8EQPlayerh) and PPC
// (CanDoubleAttack__12EQ_CharacterFP8EQPlayerUc) name it; ours was CheckArcherySuccess, but it is the double attack: it needs
// SKILL_DOUBLE_ATTACK (or ability 0xBA / 0xBB), adds AltAdvManager::CalculateDoubleAttackChance 0x004b7a9c and rolls 1..500
// against the sum. The file had no label line.
// Left on purpose (measured): attackType stays int. Mac's and PPC's unsigned char makes this function 2 bytes
// longer (it widens the byte before passing it to CalculateDoubleAttackChance 0x004b7a9c), and the build reads 0 of 4.

char EQ_Character::CanDoubleAttack(EQPlayer* unused1, int attackType)
{
    int doubleAttackChance = 0;
    if (!IHaveSkill(SKILL_DOUBLE_ATTACK)) {   // 0x004bfff5
        if (!GetAbility(0xBA) && !GetAbility(0xBB))
            return 0;
    } else {
        doubleAttackChance = Skill(SKILL_DOUBLE_ATTACK) + Level;
    }
    doubleAttackChance += g_pAltAdvManager->CalculateDoubleAttackChance(this, doubleAttackChance, attackType); // 0x004b7a9c
    int roll = RandNbr() % 500 + 1;
    char result = (char)(roll <= doubleAttackChance);
    return result;
}
