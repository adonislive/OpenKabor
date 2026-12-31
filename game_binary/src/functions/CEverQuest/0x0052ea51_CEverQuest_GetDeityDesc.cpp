
// 0x0052ea51 CEverQuest_GetDeityDesc

#include "StringTable.h"
#include "EQ_Character.h"   // the constants this file now names

#include "CEverQuest.h"
char* CEverQuest::GetDeityDesc(short deityID)   // 0x0052ea51
{
    switch ((int)deityID) {
    case DEITY_BERTOXXULOUS: return g_pStringTable->getString(STR_BERTOXXULOUS_DEITY, 0); // 0x007f9490; 0x00550efe
    case DEITY_BRISTLEBANE: return g_pStringTable->getString(STR_BRISTLEBANE_DEITY, 0); // 0x007f9490; 0x00550efe
    case DEITY_CAZIC_THULE: return g_pStringTable->getString(STR_CAZIC_THULE_DEITY, 0); // 0x007f9490; 0x00550efe
    case DEITY_INNORUUK: return g_pStringTable->getString(STR_INNORUUK_DEITY, 0); // 0x007f9490; 0x00550efe
    case DEITY_KARANA: return g_pStringTable->getString(STR_KARANA, 0); // 0x007f9490; 0x00550efe
    case DEITY_EROLLISI_MARR: return g_pStringTable->getString(STR_EROLLISI_MARR, 0); // 0x007f9490; 0x00550efe
    case DEITY_MITHANIEL_MARR: return g_pStringTable->getString(STR_MITHANIEL_MARR, 0); // 0x007f9490; 0x00550efe
    case DEITY_RODCET_NIFE: return g_pStringTable->getString(STR_RODCET_NIFE, 0); // 0x007f9490; 0x00550efe
    case DEITY_PREXUS: return g_pStringTable->getString(STR_PREXUS_DEITY, 0); // 0x007f9490; 0x00550efe
    case DEITY_QUELLIOUS: return g_pStringTable->getString(STR_QUELLIOUS, 0); // 0x007f9490; 0x00550efe
    case DEITY_SOLUSEK_RO: return g_pStringTable->getString(STR_SOLUSEK_RO_DEITY, 0); // 0x007f9490; 0x00550efe
    case DEITY_BRELL_SERILIS: return g_pStringTable->getString(STR_BRELL_SERILIS, 0); // 0x007f9490; 0x00550efe
    case DEITY_THE_TRIBUNAL: return g_pStringTable->getString(STR_THE_TRIBUNAL, 0); // 0x007f9490; 0x00550efe
    case DEITY_TUNARE: return g_pStringTable->getString(STR_TUNARE_DEITY, 0); // 0x007f9490; 0x00550efe
    case DEITY_VEESHAN: return g_pStringTable->getString(STR_VEESHAN, 0); // 0x007f9490; 0x00550efe
    case DEITY_RALLOS_ZEK: return g_pStringTable->getString(STR_RALLOS_ZEK_DEITY, 0); // 0x007f9490; 0x00550efe
    case DEITY_AGNOSTIC: return g_pStringTable->getString(STR_AGNOSTIC_DEITY, 0); // 0x007f9490; 0x00550efe
    default: return g_pStringTable->getString(STR_AGNOSTIC_DEITY, 0); // 0x007f9490; 0x00550efe
    }
}
