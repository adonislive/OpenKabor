#include "EQ_Spell.h"
#include "SpellManager.h"
#include "AltAdvManager.h"
// 0x004c712b EQ_Character_SpellFizzled  member function, ECX=this (ESI), RET 8

#include "CEverQuest.h"

#include "EQMisc.h"
// 0x004b8e5d: the definer's static EQ_Character::normal_to_special, declared in EQ_Character.h (included below) (was extern "C" int g_0x004b8e5d(int) normal_to_special, cdecl)
extern "C" inline int __cdecl EQTRACE(...) { return 0; }   // 0x00402314 EQTRACE (cdecl) -- own pick-any copy



#include "StringTable.h"

   // 3 args: the last two were on getString's 4-arg stand-in

#include "EQ_Character.h"
#include "EQPlayer.h"
// 0x004c712b

char EQ_Character::SpellFizzled(int spellGemNumber, EQ_Spell* spellData)
{
    unsigned char fizzleAdjustment;
    int cc;
    short chance;
    EQ_Spell* spell;

    fizzleAdjustment = spellData->FizzleAdj;
    if (SpawnInfo == 0 ||
        (char)SpawnInfo->Type != 0 ||
        (unsigned char)spellGemNumber > 7)
        goto LAB_743f;

    if (fizzleAdjustment > 0) goto LAB_7188;
    if ((short)TotalSpellAffects(0x70, 1, (short*)(0)) >= 0) {
        chance = 0x5f;
        goto LAB_7321;
    }

LAB_7188:
    if ((int)spellData == (int)g_pSpellManager->Spells[9] && Class != CLASS_CLERIC)
        fizzleAdjustment = 0;
    cc = Class;
    if (spellData->ClassLevel[(cc - 1) + 1] >= 0x38)
        fizzleAdjustment = 0;
    switch (cc) {
    case CLASS_SHADOWKNIGHT:
        chance = Int();
        if (spellData->ClassLevel[(Class - 1) + 1] > 0x28)
            fizzleAdjustment = 0;
        break;
    case CLASS_BARD: {
        int dexv = (short)Dex();
        chance = (dexv + (short)Cha()) / 2;
        if (fizzleAdjustment > 0xf) fizzleAdjustment = 0xf;
        break;
    }
    case CLASS_PALADIN: case CLASS_RANGER: case CLASS_BEASTLORD:
        chance = Wis();
        if (spellData->ClassLevel[(Class - 1) + 1] > 0x28)
            fizzleAdjustment = 0;
        break;
    case CLASS_NECROMANCER: case CLASS_WIZARD: case CLASS_MAGICIAN: case CLASS_ENCHANTER:
        chance = Int();
        break;
    case CLASS_CLERIC: case CLASS_DRUID: case CLASS_SHAMAN:
        chance = Wis();
        break;
    default:
        chance = 0;
        goto LAB_7321;
    }
LAB_7256:
    if (chance <= 0) goto LAB_7321;
    {
        int skillLevel;
        short level = spellData->ClassLevel[(Class - 1) + 1] - 1;
        if (level > 0x32) level = 0x32;
        if ((this->*(short (EQ_Character::*)(unsigned char))&EQ_Character::HasSkill)(spellData->Skill) == 0) {   // 0x004b9f08 (definer takes int; the caller's unsigned char kept)
            skillLevel = 0;
        } else {
            skillLevel = Skill((unsigned char)spellData->Skill);
            skillLevel += (short)TotalSpellAffects(0x70, 1, (short*)(0));
            if (skillLevel < 0) skillLevel = 0;
        }
        int rnd = RandNbr() % 0xb;
        short adj = chance / 10 + (0x12 - level) * 5 - rnd - fizzleAdjustment + skillLevel;
        if (Class == CLASS_BARD) {
            if (adj < 1) goto STORE_ONE;
            if (adj <= 0x5f) goto STORE_ADJ;
            goto STORE_5F8;
        }
        if (adj < 5) { chance = 5; goto CLAMP_DONE; }
        chance = 0x5f;
        if (adj > 0x5f) goto CLAMP_DONE;
        goto STORE_ADJ;
STORE_ONE:
        chance = 1;
        goto CLAMP_DONE;
STORE_5F8:
        chance = 0x5f;
        goto CLAMP_DONE;
STORE_ADJ:
        chance = adj;
CLAMP_DONE: ;
    }
LAB_7321:
    {
        int special = EQ_Character::normal_to_special(spellData->Skill);   // 0x004b8e5d
        if (special != 0) {
            int skillBonus = 0;
            int manaLoss = Skill(special);
            if (manaLoss > 0 && manaLoss < 0xfc) skillBonus = manaLoss / 10 + 1;
            int mastery = g_pAltAdvManager->CalculateSpellCastingMastery(this); // 0x004b7bb8
            chance += mastery + skillBonus;
            if (chance > 0x62) chance = 0x62;
        }
        spell = spellData;
        // the parameter's slot holds the roll from here on: a separate int local changes the function's size (tried)
        spellData = (EQ_Spell*)number_percent();
        int spellAffect = ((int)GetPCSpellAffect(0x60, (short*)(0)));
        if (spellAffect != 0) {
            spellAffect = *(int*)&chance + 1;
            spellData = (EQ_Spell*)spellAffect;
        }
        if ((short)(int)spellData <= chance) goto LAB_743f;

        int manaCost = ((short)spell->Mana << 2) / 10;
        int maxManaEighth = (short)Max_Mana() / 8;
        if (manaCost > maxManaEighth) manaCost = maxManaEighth;
        Mana -= (short)manaCost;
        if (Mana < 0) Mana = 0;
        EQTRACE((int)"Your spell fizzles (chance = %d < the_percent = %d)\n",chance, (short)(int)spellData);   // 0x00402314; 0x006070b8
        if (BardCastBard(spell, Class) == 0) {
            token_string_to_client(this, (int)(STR_SPELL_FIZZLE), (int)(0x121), (short)(0));
        } else {
            g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_YOU_MISS_A_NOTE_BRINGING_YOUR, 0), 0x121, 1);   // 0x007f9490; 0x00550efe ; 0x00537f99
        }
        return 1;
    }
LAB_743f:
    return 0;
}
