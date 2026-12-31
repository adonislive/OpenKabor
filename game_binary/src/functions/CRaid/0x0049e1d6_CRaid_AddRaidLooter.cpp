// ASSUMPTION BROKEN #1: "call-dup/tail-merge is the wrong family; the chat must be
// one shared else-block." The solved sibling 0x0049e26f RemoveRaidLooter DUPLICATES
// the chat call in the !IsRaidLeader leg and PASSES with EBX dedicated.
extern "C" unsigned char g_0x008092d8;


#include "StringTable.h"

#include "CEverQuest.h"

#include "CRaid.h"
#include "EQMisc.h"   // g_bNewUI
void CRaid::AddRaidLooter()   // 0x0049e1d6
{
    if (g_bNewUI) {
        if (IsInRaid()) { // 0x0049d260
            if (!IsRaidLeader()) { // 0x0049d29b
                g_pEverQuest->dsp_chat( // 0x005380fd
                    g_pStringTable->getString(STR_TO_ADD_A_LOOTER_YOU_MUST, 0)); // 0x007f9490; 0x00550efe
                return;
            }
            if (LootType == 3 && TargetIndex >= 0) {
                char* looterName = Members[TargetIndex].Name;
                if (*looterName) {
                    if (!IsRaidLooter(looterName)) { // 0x0049eac2
                        SendRaidMsg(0x17, LeaderName,   // 0x0049e9b3
                            Members[TargetIndex].Name, 0);
                    }
                    return;
                }
            }
            g_pEverQuest->dsp_chat( // 0x005380fd
                g_pStringTable->getString(STR_TO_ADD_A_LOOTER_YOU_MUST, 0)); // 0x007f9490; 0x00550efe
        }
    }
}
