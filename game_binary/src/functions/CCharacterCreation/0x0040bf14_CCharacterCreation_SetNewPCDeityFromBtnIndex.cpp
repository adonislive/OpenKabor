#include "CCharacterCreation.h"
#include "CXStr.h"
// 0x0040bf14 CCharacterCreation::SetNewPCDeityFromBtnIndex(int) - 327B
// SEH __EH_prolog (cookie 0x5d8758). Switch on btnIndex (17 cases + default).
// Local CXStr at [EBP-0x10]. Append + pass-by-value to SetSTMLTextWithoutHistory.
// Inline CXStr copy ctor with LOCK INC refcount.

#include "Interlocked.h"

#include "CStmlWnd.h"

#include "StringTable.h"


#include "EQ_PC.h"


void CCharacterCreation::SetNewPCDeityFromBtnIndex(int deityIndex)   // 0x0040bf14
{
    CXStr local;

    Deity = deityIndex;

    char* str;
    switch (deityIndex) {
    case 0:  NewPC->Deity = DEITY_AGNOSTIC; str = g_pStringTable->getString(STR_AGNOSTIC_AGNOSTICS_WILL_NOT_COMMIT_TO, 0); break; // 0x007f9490; 0x00550efe
    case 1:  NewPC->Deity = DEITY_BERTOXXULOUS; str = g_pStringTable->getString(STR_BERTOXXULOUS_THE_PLAGUEBRINGER_FOLLOWERS_OF_BERTOXXULOUS, 0); break; // 0x007f9490; 0x00550efe
    case 2:  NewPC->Deity = DEITY_BRISTLEBANE; str = g_pStringTable->getString(STR_BRISTLEBANE_KING_OF_THIEVES_FOLLOWERS_OF, 0); break; // 0x007f9490; 0x00550efe
    case 3:  NewPC->Deity = DEITY_CAZIC_THULE; str = g_pStringTable->getString(STR_CAZIC_THULE_THE_FACELESS_FOLLOWERS_OF, 0); break; // 0x007f9490; 0x00550efe
    case 4:  NewPC->Deity = DEITY_INNORUUK; str = g_pStringTable->getString(STR_INNORUUK_THE_PRINCE_OF_HATE_FOLLOWERS, 0); break; // 0x007f9490; 0x00550efe
    case 5:  NewPC->Deity = DEITY_KARANA; str = g_pStringTable->getString(STR_KARANA_THE_RAINKEEPER_FOLLOWERS_OF_KARANA, 0); break; // 0x007f9490; 0x00550efe
    case 6:  NewPC->Deity = DEITY_EROLLISI_MARR; str = g_pStringTable->getString(STR_EROLLISI_MARR_THE_QUEEN_OF_LOVE_FOLLOWERS, 0); break; // 0x007f9490; 0x00550efe
    case 7:  NewPC->Deity = DEITY_MITHANIEL_MARR; str = g_pStringTable->getString(STR_MITHANIEL_MARR_THE_LIGHTBEARER_FOLLOWERS_OF, 0); break; // 0x007f9490; 0x00550efe
    case 8:  NewPC->Deity = DEITY_RODCET_NIFE; str = g_pStringTable->getString(STR_RODCET_NIFE_THE_PRIME_HEALER_FOLLOWERS, 0); break; // 0x007f9490; 0x00550efe
    case 9:  NewPC->Deity = DEITY_PREXUS; str = g_pStringTable->getString(STR_PREXUS_THE_OCEANLORD_FOLLOWERS_OF_THE, 0); break; // 0x007f9490; 0x00550efe
    case 10: NewPC->Deity = DEITY_QUELLIOUS; str = g_pStringTable->getString(STR_QUELLIOUS_THE_TRANQUIL_FOLLOWERS_OF_THE, 0); break; // 0x007f9490; 0x00550efe
    case 11: NewPC->Deity = DEITY_SOLUSEK_RO; str = g_pStringTable->getString(STR_SOLUSEK_RO_THE_BURNING_PRINCE_FOLLOWERS, 0); break; // 0x007f9490; 0x00550efe
    case 12: NewPC->Deity = DEITY_BRELL_SERILIS; str = g_pStringTable->getString(STR_BRELL_SERILIS_THE_DUKE_OF_BELOW_FOLLOWERS, 0); break; // 0x007f9490; 0x00550efe
    case 13: NewPC->Deity = DEITY_THE_TRIBUNAL; str = g_pStringTable->getString(STR_THE_TRIBUNAL_THE_SIX_HAMMERS_FOLLOWERS, 0); break; // 0x007f9490; 0x00550efe
    case 14: NewPC->Deity = DEITY_TUNARE; str = g_pStringTable->getString(STR_TUNARE_THE_MOTHER_OF_ALL_FOLLOWERS, 0); break; // 0x007f9490; 0x00550efe
    case 15: NewPC->Deity = DEITY_VEESHAN; str = g_pStringTable->getString(STR_VEESHAN_THE_WURMQUEEN_NON_DRAGON_FOLLOWERS, 0); break; // 0x007f9490; 0x00550efe
    case 16: NewPC->Deity = DEITY_RALLOS_ZEK; str = g_pStringTable->getString(STR_RALLOS_ZEK_THE_WARLORD_FOLLOWERS_OF, 0); break; // 0x007f9490; 0x00550efe
    default: NewPC->Deity = DEITY_AGNOSTIC; str = g_pStringTable->getString(STR_AGNOSTIC_AGNOSTICS_WILL_NOT_COMMIT_TO, 0); break; // 0x007f9490; 0x00550efe
    }

    ((CXStr*)&local)->operator+=((const char*)str);

    if (DeityDescription != 0) {
        DeityDescription->SetSTMLTextWithoutHistory(*(CXStr*)&(local)); // 0x00589010
    }
}
