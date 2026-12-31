#include "EQ_Equipment.h"
// 0x004bdaaa EQ_Character_CanSecondaryAttack
// MMOBUGS's list (EQClasses.cpp:4072), Mac (__ZN12EQ_Character18CanSecondaryAttackEP8EQPlayer) and PPC
// (CanSecondaryAttack__12EQ_CharacterFP8EQPlayer) name it; ours was CheckThrowingSkill, but it is the off-hand attack, not
// throwing: it needs SKILL_DUAL_WIELD and no two-handed weapon (item types 1, 4, 0x23) in slot 13, then rolls 1..375 against
// Level, the skill and ability 0x51's bonus.

#include "EQ_Character.h"

#include "EQMisc.h"
#include "EQPlayer.h"
// 0x004bdaaa

char EQ_Character::CanSecondaryAttack(EQPlayer* unused)
{
    int skillBonus = 0;
    if (IHaveSkill(SKILL_DUAL_WIELD) == 0) {   // 0x004bfff5
        return 0;
    } else {
        EQ_Equipment* weap = (EQ_Equipment*)Inventory[13];
        unsigned char wt;
        if (weap != 0 && weap->Type == 0
            && ((wt = weap->Skill) == 1 || wt == 4 || wt == 0x23)) {
            return 0;
        } else {
            EQPlayer* ability = SpawnInfo;
            if (ability != 0 && (int)(ability)->ActorInfo != 0) {
                if (GetAbility(0x51) != 0) skillBonus = 0x20;
            }
            int r = RandNbr() % 0x177 + 1;
            char result = (char)(r <= (int)Level + (skillBonus + Skill(SKILL_DUAL_WIELD)));
            return result;
        }
    }
}
