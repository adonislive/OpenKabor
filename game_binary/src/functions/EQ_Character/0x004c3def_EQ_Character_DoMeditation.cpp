#include "EQ_PC.h"
extern "C" int g_0x00799770; // languageId global; C, decided for this address
// 0x004c3def EQ_Character_DoMeditation


#include "EQPlayer.h"
#include "EQMisc.h"   // g_LocaleIndex
// 0x004c3def

void EQ_Character::DoMeditation()
{
    if (this == 0)
        return;

    int maxMana;
    *(short*)&maxMana = Max_Mana();
    short curMana = Cur_Mana();
    if (curMana >= (short)maxMana)
        return;

    int manaRegen;
    EQPlayer* playerEntity = SpawnInfo;
    if ((char)(playerEntity)->Type == 0) {
        int intelligenceValue = Hunger;
        if (intelligenceValue == 0 || Thirst == 0)
            manaRegen = 0;
        else
            manaRegen = 1;

        if (playerEntity != 0 && (char)(playerEntity)->StandingState == 'n'
            && intelligenceValue > 0 && Thirst > 0)
            manaRegen = 2;

        if ((char)Class != CLASS_BARD && intelligenceValue > 0
            && Thirst > 0
            && ((char)(playerEntity)->StandingState == 'n' || CanMedOnHorse() != 0)) {   // 0x004c36a1
            if (IHaveSkill(SKILL_MEDITATE) != 0) {   // 0x004bfff5
                short med = IHaveSkill(SKILL_MEDITATE);   // 0x004bfff5
                g_pCharInfo->CheckSkillImprove(SKILL_MEDITATE, 1.0f);
                manaRegen = 3;
                if (med > 1)
                    manaRegen = 4;
                if (med > 0xe)
                    manaRegen += (int)med / 0xf;
            }
        }

        if (g_LocaleIndex == 1 && Level < 0x15) {
            if (StandingState == 'n')
                manaRegen += 10;
            else
                manaRegen += 6;
        }

        EQPlayer* ent = SpawnInfo;
        if (ent != 0 && (int)(ent)->ActorInfo != 0
            && (char)(ent)->Type == 0) {
            manaRegen += GetAbility(0xe0);
            if (GetAbility(0x77) != 0)
                manaRegen += 1;
        }

        if (SpawnInfo != 0
            && (char)SpawnInfo->Type == 0) {
            if (Level > 0x3d)
                manaRegen += 1;
            if (Level > 0x3f)
                manaRegen += 1;
        }

        if (((int)GetPCSpellAffect(0x65, (short*)(0))) != 0)
            manaRegen += 1;

        int mod = TotalItemSpellAffects(0xf);   // 0x004c1235
        if (mod > 0xf)
            mod = 0xf;
        if (mod != 0)
            manaRegen += mod;
    } else {
        short skill = IHaveSkill(SKILL_MEDITATE);   // 0x004bfff5
        if (skill >= 100) {
            manaRegen = 6;
            goto LAB_f93;
        }
        manaRegen = 4;
    }

    if (manaRegen > 0x41)
        manaRegen = 0x41;
LAB_f93:
    Mana += (short)manaRegen;
    if (manaRegen < 0)
        Cur_Mana();
}
