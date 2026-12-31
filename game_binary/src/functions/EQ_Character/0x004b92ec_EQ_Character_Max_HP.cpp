#include "AltAdvManager.h"
// 0x004b92ec EQ_Character_Max_HP - real C++



#include "EQ_Character.h"
#include "EQPlayer.h"

int EQ_Character::Max_HP(int skipAltAdvBonus)
{
    short baseHpPerLevel = 0x14;
    unsigned char lvl;
    switch (Class) {
    case CLASS_PALADIN:
    case CLASS_SHADOWKNIGHT:
        lvl = Level;
        if (lvl < 0x23) baseHpPerLevel = 0x15;
        else if (lvl < 0x2d) goto LAB_16;
        else if (lvl < 0x33) goto LAB_17;
        else if (lvl < 0x38) baseHpPerLevel = 0x18;
        else baseHpPerLevel = (lvl < 0x3c) ? 0x19 : 0x1a;
        break;
    case CLASS_WARRIOR:
        lvl = Level;
        if (lvl < 0x14) { LAB_16: baseHpPerLevel = 0x16; }
        else if (lvl < 0x1e) { LAB_17: baseHpPerLevel = 0x17; }
        else if (lvl < 0x28) baseHpPerLevel = 0x19;
        else if (lvl < 0x35) baseHpPerLevel = 0x1b;
        else if (lvl < 0x39) baseHpPerLevel = 0x1c;
        else baseHpPerLevel = (lvl < 0x3c) ? 0x1d : 0x1e;
        break;
    case CLASS_RANGER:
        baseHpPerLevel = (Level < 0x3a) ? 0x14 : 0x15;
        break;
    case CLASS_MONK:
    case CLASS_BARD:
    case CLASS_ROGUE:
    case CLASS_BEASTLORD:
        lvl = Level;
        if (lvl < 0x33) baseHpPerLevel = 0x12;
        else baseHpPerLevel = (lvl < 0x3a) ? 0x13 : 0x14;
        break;
    case CLASS_CLERIC:
    case CLASS_DRUID:
    case CLASS_SHAMAN:
        baseHpPerLevel = 0xf;
        break;
    case CLASS_NECROMANCER:
    case CLASS_WIZARD:
    case CLASS_MAGICIAN:
    case CLASS_ENCHANTER:
        baseHpPerLevel = 0xc;
    }

    int baseHp = GetHPFromItems();   // 0x004b917d
    int hp = (int)Level * (int)baseHpPerLevel;
    hp += GetHPFromStamina(hp) + baseHp;   // 0x004b92bf
    if (skipAltAdvBonus == 0) {
        hp += g_pAltAdvManager->CalculateMaxHPAA((EQ_PC*)this, hp); // 0x004b7bfc
    }
    hp += (int)TotalSpellAffects(0x45, 1, 0);
    EQPlayer* entity = SpawnInfo;
    if (entity != 0 && (char)(entity)->Type == 0)
        hp += 5;
    EQPlayer* e2 = SpawnInfo;
    if (e2 != 0)
        e2->HpMax = hp;
    if (hp > 0x7fff)
        hp = 0x7fff;
    return hp;
}
