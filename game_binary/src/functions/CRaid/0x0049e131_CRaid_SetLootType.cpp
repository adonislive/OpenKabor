#include "EQ_PC.h"

// 0x0049e131 CRaid_SetLootType

#include <string.h>  // strlen (the real C runtime header)
#include <stdlib.h>  // atoi (the real C runtime header)
#include <ctype.h>  // isdigit (the real C runtime header)
extern "C" unsigned char g_0x008092d8;


#include "StringTable.h"

#include "CEverQuest.h"

#include "CRaid.h"
#include "EQMisc.h"   // g_bNewUI
void CRaid::SetLootType(char* param)   // 0x0049e131
{
    if (!g_bNewUI) return;
    if (!IsInRaid()) return; // 0x0049d260
    if (IsRaidLeader() // 0x0049d29b
        && strlen(param) == 1  // 0x005c69d0
        && isdigit((int)*(signed char*)param))  // 0x005c85a4
    {
        int val = atoi(param);  // 0x005c67f6
        if (val < 1) return;
        if (val > 3) return;
        if (val == LootType) return;
        LootType = val;
        char* name = g_pCharInfo->Name;
        SendRaidMsg(0x16, name, name, val);   // 0x0049e9b3
    }
    else {
        g_pEverQuest->dsp_chat( // 0x005380fd
            g_pStringTable->getString(STR_TO_SET_THE_LOOT_TYPE_ENTER, 0)); // 0x007f9490; 0x00550efe
    }
}
