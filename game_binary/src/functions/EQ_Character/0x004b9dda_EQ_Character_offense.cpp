#include "EQ_Equipment.h"
#include "EQ_Item.h"
// 0x004b9dda EQ_Character_offense
// thiscall, RET 4, this=ESI, returns short

#include "EQPlayer.h"


#include "EQ_Character.h"

#pragma optimize("y", off)
// 0x004b9dda
short EQ_Character::offense(unsigned char skillId)
{
    int skillBonus = 0;
    short offenseRating = 0;

    if (skillId == 0xff) {
        EQ_Equipment* p = (EQ_Equipment*)Inventory[13];
        if (p == 0 || (char)p->Type != 0) {
            skillId = 0x1c;
        } else {
            skillId = SpawnInfo->SkillUsed(p->Skill); // 0x0050ba7e
        }
    }

    if ((this->*(short (EQ_Character::*)(unsigned char))&EQ_Character::IHaveSkill)(skillId)) {   // 0x004bfff5 (definer takes int)
        offenseRating = Skill(skillId);
    }

    int attr;
    if (skillId == SKILL_ARCHERY || skillId == SKILL_THROWING)
        attr = ((short)Dex());
    else
        attr = ((short)Str());

    if (attr >= 0x4b)
        skillBonus = (2 * attr - 0x96) / 3;
    offenseRating += skillBonus;

    short spellAffects = ((int)TotalSpellAffects(2, 0, (short*)(0)));
    short spellMod = TotalItemSpellAffects(2);   // 0x004c1235
    if (IsSpellAffectingPC(0x982)) {   // 0x004c70e7
        spellMod += 100;
        spellAffects -= 100;
    }
    if (spellMod > 0xfa)
        spellMod = 0xfa;
    offenseRating += spellMod + spellAffects;

    if (Class == CLASS_RANGER && Level > 0x36)
        offenseRating = offenseRating + (unsigned short)Level * 4 - 0xd8;

    if (offenseRating < 1)
        offenseRating = 1;
    return offenseRating;
}
#pragma optimize("", on)
