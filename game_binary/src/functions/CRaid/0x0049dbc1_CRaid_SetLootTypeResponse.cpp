
// 0x0049dbc1 CRaid_SetLootTypeResponse
#include <stdlib.h>  // _itoa (the real C runtime header)
#include "StringTable.h"   // the constants this file now names

#include "CEverQuest.h"


#include "Packets.h"   // RaidGeneral_Struct, the raid messages
#include "CRaid.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
void CRaid::SetLootTypeResponse(char* msg)   // 0x0049dbc1
{
    char numBuf[0x34];
    char buf[0x200];
    int type = (int)((RaidGeneral_Struct*)msg)->parameter;
    switch (type) {
    case 1:
        _itoa(0x13ED, numBuf, 10);  // 0x005d65ab
        break;
    case 2:
        _itoa(0x13EE, numBuf, 10);  // 0x005d65ab
        break;
    case 3:
        _itoa(0x13EF, numBuf, 10);  // 0x005d65ab
        break;
    }
    build_token_string_PARAM((char*)(buf), (int)(STR_THE_LOOT_TYPE_IS_NOW_T1), (char*)(numBuf), 0, 0, 0, 0, 0, 0, 0, 0);
    g_pEverQuest->dsp_chat(buf, 0x111, 1); // 0x00537f99
}
