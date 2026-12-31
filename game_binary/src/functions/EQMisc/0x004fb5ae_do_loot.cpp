#include "EQPlayer.h"

// 0x004fb5ae /loot


#include "StringTable.h"


#include "CEverQuest.h"

class EQPlayer;   // Mac / PPC parameter type of do_loot
// 0x004fb5ae
void do_loot(EQPlayer*, char*)
{
    EQPlayer* corpse = g_pTarget;
    if (!corpse) {
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_YOU_MUST_FIRST_TARGET_A_CORPSE, (bool*)(corpse)), 0x111, 1);   // 0x007f9490; 0x00550efe ; 0x00537f99
        return;
    }
    g_pEverQuest->LootCorpse(corpse, 0); // 0x00547808
}
