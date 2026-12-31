
// 0x0052d5f1 CEverQuest_GetClassDesc

#include "StringTable.h"
#include "EQ_Character.h"   // the constants this file now names

#include "CEverQuest.h"
char* CEverQuest::GetClassDesc(short classID)   // 0x0052d5f1
{
    switch ((int)classID) {
    case CLASS_WARRIOR: return g_pStringTable->getString(STR_WARRIOR, 0); // 0x007f9490; 0x00550efe
    case CLASS_CLERIC: return g_pStringTable->getString(STR_CLERIC, 0); // 0x007f9490; 0x00550efe
    case CLASS_PALADIN: return g_pStringTable->getString(STR_PALADIN, 0); // 0x007f9490; 0x00550efe
    case CLASS_RANGER: return g_pStringTable->getString(STR_RANGER, 0); // 0x007f9490; 0x00550efe
    case CLASS_SHADOWKNIGHT: return g_pStringTable->getString(STR_SHADOW_KNIGHT, 0); // 0x007f9490; 0x00550efe
    case CLASS_DRUID: return g_pStringTable->getString(STR_DRUID, 0); // 0x007f9490; 0x00550efe
    case CLASS_MONK: return g_pStringTable->getString(STR_MONK, 0); // 0x007f9490; 0x00550efe
    case CLASS_BARD: return g_pStringTable->getString(STR_BARD, 0); // 0x007f9490; 0x00550efe
    case CLASS_ROGUE: return g_pStringTable->getString(STR_ROGUE, 0); // 0x007f9490; 0x00550efe
    case CLASS_SHAMAN: return g_pStringTable->getString(STR_SHAMAN, 0); // 0x007f9490; 0x00550efe
    case CLASS_NECROMANCER: return g_pStringTable->getString(STR_NECROMANCER, 0); // 0x007f9490; 0x00550efe
    case CLASS_WIZARD: return g_pStringTable->getString(STR_WIZARD, 0); // 0x007f9490; 0x00550efe
    case CLASS_MAGICIAN: return g_pStringTable->getString(STR_MAGICIAN, 0); // 0x007f9490; 0x00550efe
    case CLASS_ENCHANTER: return g_pStringTable->getString(STR_ENCHANTER, 0); // 0x007f9490; 0x00550efe
    case CLASS_BEASTLORD: return g_pStringTable->getString(STR_BEASTLORD, 0); // 0x007f9490; 0x00550efe
    case CLASS_MERCHANT: return g_pStringTable->getString(STR_MERCHANT, 0); // 0x007f9490; 0x00550efe
    case CLASS_BANKER: return g_pStringTable->getString(STR_BANKER, 0); // 0x007f9490; 0x00550efe
    case CLASS_WARRIOR_GM: return g_pStringTable->getString(STR_WARRIOR_GM, 0); // 0x007f9490; 0x00550efe
    case CLASS_CLERIC_GM: return g_pStringTable->getString(STR_CLERIC_GM, 0); // 0x007f9490; 0x00550efe
    case CLASS_PALADIN_GM: return g_pStringTable->getString(STR_PALADIN_GM, 0); // 0x007f9490; 0x00550efe
    case CLASS_SHADOWKNIGHT_GM: return g_pStringTable->getString(STR_SHADOWKNIGHT_GM, 0); // 0x007f9490; 0x00550efe
    case CLASS_RANGER_GM: return g_pStringTable->getString(STR_RANGER_GM, 0); // 0x007f9490; 0x00550efe
    case CLASS_DRUID_GM: return g_pStringTable->getString(STR_DRUID_GM, 0); // 0x007f9490; 0x00550efe
    case CLASS_MONK_GM: return g_pStringTable->getString(STR_MONK_GM, 0); // 0x007f9490; 0x00550efe
    case CLASS_BARD_GM: return g_pStringTable->getString(STR_BARD_GM, 0); // 0x007f9490; 0x00550efe
    case CLASS_ROGUE_GM: return g_pStringTable->getString(STR_ROGUE_GM, 0); // 0x007f9490; 0x00550efe
    case CLASS_SHAMAN_GM: return g_pStringTable->getString(STR_SHAMAN_GM, 0); // 0x007f9490; 0x00550efe
    case CLASS_NECROMANCER_GM: return g_pStringTable->getString(STR_NECROMANCER_GM, 0); // 0x007f9490; 0x00550efe
    case CLASS_WIZARD_GM: return g_pStringTable->getString(STR_WIZARD_GM, 0); // 0x007f9490; 0x00550efe
    case CLASS_MAGICIAN_GM: return g_pStringTable->getString(STR_MAGICIAN_GM, 0); // 0x007f9490; 0x00550efe
    case CLASS_ENCHANTER_GM: return g_pStringTable->getString(STR_ENCHANTER_GM, 0); // 0x007f9490; 0x00550efe
    case CLASS_BEASTLORD_GM: return g_pStringTable->getString(STR_BEASTLORD_GM, 0); // 0x007f9490; 0x00550efe
    default: return g_pStringTable->getString(STR_UNKNOWN_CLASS, 0); // 0x007f9490; 0x00550efe
    }
}
