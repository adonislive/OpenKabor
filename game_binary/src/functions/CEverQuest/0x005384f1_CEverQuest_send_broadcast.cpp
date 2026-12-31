#include "EQ_CharCreateS.h"
#include "StringTable.h"   // the constants this file now names
#include "EQ_CharSelS.h"
#include "EQPlayer.h"

// 0x005384f1 CEverQuest::send_broadcast
extern "C" char g_0x00798560;   // passed_solo (EQMisc.h)

#include "CEverQuest.h"

#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
void CEverQuest::send_broadcast()   // 0x005384f1
{
    int doIt = 0;
    if (!g_pCharCreateS && !g_pCharSelS) {
        doIt = 1;
    } else if (g_pEverQuest->GameState == 5) {
        doIt = 1;
    }
    if (doIt) {
        if (passed_solo) return;
        if (passed_tutorial) return;
        char buf[2112];
        build_token_string_PARAM((char*)(buf), (int)(STR_BROADCASTS_SENT), g_pSelf->Name, (char*)(InputBuffer), 0, 0, 0, 0, 0, 0, 0);
        SendNewText(6, 0, InputBuffer);
        build_token_string_PARAM((char*)(buf), (int)(STR_YOU_BROADCAST), (char*)(InputBuffer), 0, 0, 0, 0, 0, 0, 0, 0);
        dsp_chat(buf, 0x111, 1);
    }
}
