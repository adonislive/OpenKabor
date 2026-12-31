#include "EQ_Equipment.h"
#include "EQ_Spell.h"
#include "SpellManager.h"
// 0x004b8efd EQ_Character_Skill
// thiscall (this=ESI), RET 4, EBP frame

extern "C" int GetSkillLimit(unsigned short effectiveLevel, unsigned short classId, int skillId, void *self);  // 0x004efa1a; GetSkillLimit __cdecl
extern "C" bool IsValidSpellIndex(int spellId);  // 0x004d79ea; IsValidSpellIndex __cdecl

#include "EQ_PC.h"
#include "EQPlayer.h"

#pragma optimize("y", off)
// 0x004b8efd
int EQ_Character::Skill(int skillId)
{
    int sid = skillId;
    int skillLevel = Skills[skillId];

    if (SpawnInfo != 0 &&
        SpawnInfo->Type == 0 &&
        (char)SpawnInfo->IsGameMaster == 0) {
        unsigned char characterLevel = Level;
        unsigned char questDataLevel = ((EQ_PC*)this)->HighestLevel;
        int effectiveLevel = characterLevel;
        if (characterLevel < questDataLevel) {
            effectiveLevel = characterLevel + 2;
            if (questDataLevel < characterLevel + 2)
                effectiveLevel = questDataLevel;
        }
        int limit = GetSkillLimit(effectiveLevel,   // 0x004efa1a
                                 (unsigned short)Class,
                                 sid, this);
        int sl = (Skills)[skillId];
        int lvl = (sl < limit) ? sl : limit;
        short racial = GetInherentRacialSkillLevel(sid, (unsigned short)Race);   // 0x004b9fac
        skillLevel = lvl;
        if (lvl <= racial)
            skillLevel = racial;
    }

    if (SpawnInfo != 0 &&
        SpawnInfo->Type == 0) {
        _GAMEBUFFINFO* affect = GetPCSpellAffect(0x7a, 0);
        if (affect != 0) {
            if (IsValidSpellIndex(affect->SpellId)) {   // 0x004d79ea
                int idx = affect->SpellId;
                EQ_Spell* spellPtr;
                if (idx < 0 || idx >= 0xfa0)
                    spellPtr = g_pSpellManager->DefaultSpell;
                else
                    spellPtr = g_pSpellManager->Spells[idx];
                if (spellPtr != 0 && spellPtr->Base[0] == sid) {
                    char eff = (char)spellPtr->Calc[0];
                    if (eff > 0 && eff < 0x65)
                        skillLevel = (100 - eff) * skillLevel / 100;
                }
            }
        }
    }

    if (skillLevel < 0xfc) {
        int bonus = 0;
        if (SpawnInfo != 0 &&
            SpawnInfo->Type == 0) {
            EQ_Item** slot = &Inventory[1];
            int count = 0x15;
            do {
                EQ_Equipment* item = (EQ_Equipment*)*slot;
                if (item != 0 && item->Type == 0 &&
                    item->SkillModType == skillId) {
                    short eqBonus = item->SkillModValue;
                    if (eqBonus != 0 && eqBonus > bonus)
                        bonus = eqBonus;
                }
                slot++;
                count--;
            } while (count != 0);
            if (bonus != 0)
                skillLevel += bonus * skillLevel / 100;
            if (skillId == SKILL_PICK_LOCK) {
                int it = (int)Inventory[0];
                if (it != 0 && ((EQ_Equipment*)it)->Skill == 0xc &&
                    (char)((EQ_Equipment*)it)->SkillModType == 0x23 && ((EQ_Equipment*)it)->SkillModValue != 0) {
                    skillLevel += ((EQ_Equipment*)it)->SkillModValue * skillLevel / 100;
                }
            }
            if (skillLevel > 0xfc)
                skillLevel = 0xfc;
        }
    }

    return skillLevel;
}
#pragma optimize("y", on)
