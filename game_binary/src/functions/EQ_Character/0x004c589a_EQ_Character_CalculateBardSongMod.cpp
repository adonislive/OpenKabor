#include "EQ_Spell.h"
#include "StringTable.h"   // the constants this file now names
#include "SpellManager.h"
// 0x004c589a EQ_Character_CalculateBardSongMod

extern "C" bool IsValidSpellIndex(int spellIndex);              // 0x004d79ea; IsValidSpellIndex



#include "EQ_Character.h"
#include "AltAdvManager.h"
#include "EQMisc.h"   // token_string_to_client 0x004ef3bd
#include "EQPlayer.h"
#include "EQPMInfo.h"
// 0x004c589a

int EQ_Character::CalculateBardSongMod(short spellId)
{
    int totalModifier = 10;
    EQ_Spell* spellData;
    int mastery = 0;
    int bonus = 0;
    int messageId;
    int skillId;
    int mod;
    char skill;

    if (SpawnInfo == 0 || (int)SpawnInfo->ActorInfo == 0)
        return 0;

    spellData = 0;
    {
        int tempValue = spellId;
        if (IsValidSpellIndex(tempValue)) {   // 0x004d79ea
            if (tempValue < 0 || tempValue >= 4000)
                spellData = g_pSpellManager->DefaultSpell;
            else
                spellData = g_pSpellManager->Spells[tempValue];
        }
    }

    SpawnInfo->ActorInfo->BardSongModifier = 10;

    if (SpawnInfo != 0) {
        if ((int)SpawnInfo->ActorInfo != 0 && SpawnInfo->ActorInfo->ActiveDiscipline == 0x1d)
            totalModifier = 0x1c;
    }

    skill = (char)spellData->Skill;
    switch (skill) {
    case 0xc:  skillId = 0x19; messageId = 0x198; break;
    case 0x31: skillId = 0x18; messageId = 0x197; break;
    case 0x36: skillId = 0x17; messageId = 0x196; break;
    case 0x46: skillId = 0x1a; messageId = 0x195; break;
    default:
        {
            bonus = TotalSpellAffects('v', 1, 0);
            if (bonus > 0x1c)
                bonus = 0x1c;
            mastery = g_pAltAdvManager->CalculateSingingMasteryMod(this, totalModifier); // 0x004b79ab
            int highest = GetBardInstrumentMod(0x32);   // 0x004c584e
            if (totalModifier < highest)
                totalModifier = highest;
            goto aftermerge;
        }
    }

    mod = GetBardInstrumentMod((short)skillId);   // 0x004c584e
    if (mod != 0) {
        if ((this->*(short (EQ_Character::*)(unsigned char))&EQ_Character::HasSkill)(spellData->Skill) != 0) {   // 0x004b9f08 (definer takes int skillId)
            if (totalModifier < mod)
                totalModifier = mod;
        } else {
            token_string_to_client(this, (int)(STR_NO_INSTRUMENT_SKILL), (int)(0x121), (short)(0));
            return 0;
        }
    } else {
        if (spellData->NoExpendReagent[0] != -1) {
            token_string_to_client(this, messageId, (int)(0x121), (short)(0));
            return 0;
        }
    }
    mastery = g_pAltAdvManager->CalculateInstrumentMasteryMod(this); // 0x004b7a1a

aftermerge:
    totalModifier += bonus + mastery;
    if (totalModifier > 0x1c && spellData->SpellAffectIndex(3)) // 0x004d79c8
        totalModifier = 0x1c;
    SpawnInfo->ActorInfo->BardSongModifier = (short)totalModifier;
    return 1;
}
