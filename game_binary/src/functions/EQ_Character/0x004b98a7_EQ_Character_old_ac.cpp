#include "EQ_Equipment.h"
#include "AltAdvManager.h"
// 0x004b98a7 EQ_Character_old_ac


#include "EQ_Character.h"

#include "EQPlayer.h"

// 0x004b98a7

short EQ_Character::old_ac(int applyLevelCap)
{
    int ac = 0;
    int shieldBonus = 0;
    int agi = (short)Agi();

    int slot = 1;
    do {
        EQ_Equipment* equipment = (EQ_Equipment*)Inventory[slot];
        if (equipment != 0 && equipment->Type == 0) {
            int v;
            if (slot == 0xe && equipment->Skill == 8) {
                shieldBonus = equipment->ArmorClass;
            }
            if ((char)equipment->RecSkill == 0 && (char)equipment->RecLevel == 0) {
                v = equipment->ArmorClass;
            } else {
                EQPlayer* player = SpawnInfo;
                if (player == 0) goto next;
                unsigned char sk = player->SkillUsed(equipment->Skill); // 0x0050ba7e
                v = AntiTwinkAdj(equipment, equipment->ArmorClass, sk);
            }
            ac += v;
        }
    next:
        slot++;
    } while (slot < 0x15);

    if (!IsMage()) {
        ac = (ac << 2) / 3;
    }

    int zero = 0;
    if (applyLevelCap != zero && (int)SpawnInfo != zero
        && SpawnInfo->Type == 0
        && Level < 0x32) {
        int cap = Level * 6 + 0x19;
        if (ac > cap) ac = cap;
    }

    ac += GetClassACBonus(agi);
    if (ac < 0) ac = 0;

    if (IsMage()) {
        ac += Skill(SKILL_DEFENSE) / 2;
        ac += (int)TotalSpellAffects(1, 1, (short*)zero) / 3;
    } else {
        ac += Skill(SKILL_DEFENSE) / 3;
        ac += (int)TotalSpellAffects(1, 1, (short*)zero) / 4;
    }

    if (agi > 0x46) {
        ac += agi / 0x14;
    }
    if (ac < zero) ac = 0;

    EQPlayer* player2 = SpawnInfo;
    if (player2 == (EQPlayer*)zero || (char)(player2)->Type != 0) {
        goto done;
    }

    {
    int aaId = 0x15e;
    switch (Class) {
    case CLASS_WARRIOR:  aaId = 0x1ae; break;
    case CLASS_CLERIC:
    case CLASS_PALADIN:
    case CLASS_SHADOWKNIGHT:
    case CLASS_BARD:  aaId = 0x193; break;
    case CLASS_RANGER:
    case CLASS_SHAMAN: aaId = 0x177; break;
    case CLASS_MONK:  aaId = 0x13b; break;
    }
    aaId += g_pAltAdvManager->CalculateMitigationBoost(this, aaId); // 0x004b7b48
    if (shieldBonus != 0) aaId += shieldBonus;

    if (ac <= aaId || applyLevelCap == 0) {
        goto done;
    }
    unsigned char level = Level;
    int excess = ac - aaId;
    ac = aaId;
    if (level < 0x32 || excess <= 0) {
        goto done;
    }

    unsigned char cls = Class;
    int div2;
    switch (cls) {
    case CLASS_PALADIN:
    case CLASS_SHADOWKNIGHT:
        if (level < 0x3e) div2 = 6;
        else div2 = (level < 0x40) + 4;
        break;
    case CLASS_WARRIOR:
        if (level < 0x3e) div2 = 5;
        else div2 = (level < 0x40) + 3;
        break;
    case CLASS_RANGER:
    case CLASS_BEASTLORD:
        if (level < 0x3e) div2 = 10;
        else if (level < 0x3f) div2 = 9;
        else div2 = (level < 0x40) + 7;
        break;
    case CLASS_MONK:
    case CLASS_ROGUE:
        if (level < 0x3e) {
            /* fall through to default */
        } else {
            if (level < 0x3f) div2 = 0x12;
            else if (level < 0x40) div2 = 0x10;
            else div2 = ((level < 0x41) ? 2 : 0) + 0xc;
            break;
        }
    default:
        div2 = 0x14;
        break;
    case CLASS_BARD:
        if (level < 0x3e) div2 = 8;
        else div2 = (level < 0x40) + 6;
        ac = excess / div2 + aaId;
        goto done;
    }
    ac = excess / div2 + aaId;
    }
done:
    return (short)ac;
}
