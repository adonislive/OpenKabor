#include "EQ_CharCreateS.h"
#include "StringTable.h"   // the constants this file now names
#include "EQ_CharSelS.h"
#include "EQPlayer.h"
extern char g_0x00799b8c; // leading byte gate
// 0x005368d9 CEverQuest::send_private
// The same shell as send_broadcast 0x005384f1, without its leading byte check; the same doIt logic as send_petition
// 0x0053685c, with a simpler body.
extern "C" char g_0x00798560;   // passed_solo (EQMisc.h)

#include "CEverQuest.h"

#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
void CEverQuest::send_private()   // 0x005368d9
{
    if (g_0x00799b8c) return;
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
        build_token_string_PARAM((char*)(buf), (int)(STR_GMSAYS_SENT), g_pSelf->Name, (char*)(InputBuffer), 0, 0, 0, 0, 0, 0, 0);
        SendNewText(0xb, 0, InputBuffer);
        build_token_string_PARAM((char*)(buf), (int)(STR_YOU_GMSAY), (char*)(InputBuffer), 0, 0, 0, 0, 0, 0, 0, 0);
        dsp_chat(buf, 0, 1);
    }
}
