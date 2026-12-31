// 0x0049e26f CRaid_RemoveRaidLooter
// C2 -- ASSUMPTION BROKEN: "the 3rd const-0 seed has to sit in the char-check's
// fail leg (which pairs it against the SendRaidMsg 0x0049e9b3 block -> push-ebx cross-jump hoist)."
// Here the seed is a dsp copy in the !IsRaidLeader() leg instead. The char-check's
// two successors are then exactly V1's (dsp_chat 0x005380fd tail vs SendRaidMsg 0x0049e9b3) -- the CFG that the
// ORIGINAL has and does not hoist. Tail-merge should fold copy A into the tail.
extern "C" unsigned char g_0x008092d8;


#include "StringTable.h"

#include "CEverQuest.h"

#include "CRaid.h"
#include "EQMisc.h"   // g_bNewUI
void CRaid::RemoveRaidLooter()   // 0x0049e26f
{
    if (g_bNewUI) {
        if (IsInRaid()) { // 0x0049d260
            if (!IsRaidLeader()) { // 0x0049d29b
                g_pEverQuest->dsp_chat( // 0x005380fd
                    g_pStringTable->getString(STR_TO_REMOVE_A_LOOTER_YOU_MUST, 0)); // 0x007f9490; 0x00550efe
                return;
            }
            if (LootType == 3 && TargetIndex >= 0) {
                char* looterName = Members[TargetIndex].Name;
                if (*looterName) {
                    SendRaidMsg(0x18, LeaderName, looterName, 0);   // 0x0049e9b3
                    return;
                }
            }
            g_pEverQuest->dsp_chat( // 0x005380fd
                g_pStringTable->getString(STR_TO_REMOVE_A_LOOTER_YOU_MUST, 0)); // 0x007f9490; 0x00550efe
        }
    }
}
