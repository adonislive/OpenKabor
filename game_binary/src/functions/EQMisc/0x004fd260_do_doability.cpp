#include "EQPlayer.h"

// 0x004fd260 /doability

#include <stdlib.h>  // atoi (the real C runtime header)
extern "C" short g_0x007d026c[6];   // g_AbilityList (EQMisc.h)
extern "C" short g_0x007d0264[4];   // g_DoAbilityList (EQMisc.h)

#include "EQ_PC.h"


#include "StringTable.h"


#include "CEverQuest.h"
#include "EQMisc.h"   // allowslashcommand 0x004f3cbb

class EQPlayer;   // Mac / PPC parameter type of do_doability
// 0x004fd260
void do_doability(EQPlayer* unused, char* abilityIdStr) {
    if (!allowslashcommand()) return;
    int idx = atoi(abilityIdStr) - 1;  // 0x005c67f6
    if (idx >= 0) {
        short* skillIdPtr;
        if (idx < 6) {
            skillIdPtr = &g_AbilityList[idx];
        } else if (idx < 10) {
            skillIdPtr = &g_DoAbilityList[idx - 6];
        } else {
            g_pEverQuest->dsp_chat( // 0x00537f99
                g_pStringTable->getString(STR_FORMAT_DOABILITY_1_10, 0), 0x111, 1); // 0x007f9490; 0x00550efe
            g_pEverQuest->dsp_chat( // 0x00537f99
                g_pStringTable->getString(STR_1_6_ARE_ABILITIES_7_10, 0), 0x111, 1); // 0x007f9490; 0x00550efe
            return;
        }
        if (*skillIdPtr == -1) return;
        g_pCharInfo->UseSkill((unsigned char)*skillIdPtr, g_pTarget); // 0x004bdf2f
        return;
    }
    g_pEverQuest->dsp_chat( // 0x00537f99
        g_pStringTable->getString(STR_FORMAT_DOABILITY_1_10, 0), 0x111, 1); // 0x007f9490; 0x00550efe
    g_pEverQuest->dsp_chat( // 0x00537f99
        g_pStringTable->getString(STR_1_6_ARE_ABILITIES_7_10, 0), 0x111, 1); // 0x007f9490; 0x00550efe
}
