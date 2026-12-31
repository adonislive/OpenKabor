extern int g_0x0079975c; // best guess: g_zoneWeatherType

// 0x0052d997 CEverQuest_GetLangDesc

#include "StringTable.h"

#include "CEverQuest.h"
char* CEverQuest::GetLangDesc(short langID)   // 0x0052d997
{
    switch ((int)langID) {
    case 0:
        if (g_0x0079975c != 0)
            return g_pStringTable->getString(STR_HUMAN_TONGUE, 0); // 0x007f9490; 0x00550efe
        else
            return g_pStringTable->getString(STR_COMMON_TONGUE, 0); // 0x007f9490; 0x00550efe
    case 1: return g_pStringTable->getString(STR_BARBARIAN_LANGUAGE, 0); // 0x007f9490; 0x00550efe
    case 2: return g_pStringTable->getString(STR_ERUDIAN, 0); // 0x007f9490; 0x00550efe
    case 3: return g_pStringTable->getString(STR_ELVISH, 0); // 0x007f9490; 0x00550efe
    case 4: return g_pStringTable->getString(STR_DARK_ELVISH, 0); // 0x007f9490; 0x00550efe
    case 5: return g_pStringTable->getString(STR_DWARVISH, 0); // 0x007f9490; 0x00550efe
    case 6: return g_pStringTable->getString(STR_TROLL_LANGUAGE, 0); // 0x007f9490; 0x00550efe
    case 7: return g_pStringTable->getString(STR_OGRE_LANGUAGE, 0); // 0x007f9490; 0x00550efe
    case 8: return g_pStringTable->getString(STR_GNOMISH, 0); // 0x007f9490; 0x00550efe
    case 9: return g_pStringTable->getString(STR_HALFLING_LANGUAGE, 0); // 0x007f9490; 0x00550efe
    case 13: return g_pStringTable->getString(STR_FROGLOK_LANGUAGE, 0); // 0x007f9490; 0x00550efe
    case 14: return g_pStringTable->getString(STR_GOBLIN_LANGUAGE, 0); // 0x007f9490; 0x00550efe
    case 15: return g_pStringTable->getString(STR_GNOLL_LANGUAGE, 0); // 0x007f9490; 0x00550efe
    case 16: return g_pStringTable->getString(STR_COMBINE_TONGUE, 0); // 0x007f9490; 0x00550efe
    case 17: return g_pStringTable->getString(STR_ELDER_TEIRDAL, 0); // 0x007f9490; 0x00550efe
    case 18: return g_pStringTable->getString(STR_LIZARDMAN, 0); // 0x007f9490; 0x00550efe
    case 19: return g_pStringTable->getString(STR_ORCISH, 0); // 0x007f9490; 0x00550efe
    case 20: return g_pStringTable->getString(STR_FAERIE, 0); // 0x007f9490; 0x00550efe
    case 10: return g_pStringTable->getString(STR_THIEVES_CANT, 0); // 0x007f9490; 0x00550efe
    case 21: return g_pStringTable->getString(STR_DRAGON_LANGUAGE, 0); // 0x007f9490; 0x00550efe
    case 11: return g_pStringTable->getString(STR_OLD_ERUDIAN, 0); // 0x007f9490; 0x00550efe
    case 12: return g_pStringTable->getString(STR_ELDER_ELVISH, 0); // 0x007f9490; 0x00550efe
    case 22: return g_pStringTable->getString(STR_ELDER_DRAGON, 0); // 0x007f9490; 0x00550efe
    case 23: return g_pStringTable->getString(STR_DARK_SPEECH, 0); // 0x007f9490; 0x00550efe
    case 24: return g_pStringTable->getString(STR_VAH_SHIR_LANGUAGE, 0); // 0x007f9490; 0x00550efe
    default: return g_pStringTable->getString(STR_AN_UNKNOWN_TONGUE, 0); // 0x007f9490; 0x00550efe
    }
}
