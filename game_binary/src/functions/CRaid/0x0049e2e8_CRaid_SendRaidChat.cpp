extern "C" unsigned char g_0x007985f0[];   // container of the data around 0x007985f0

// 0x0049e2e8 CRaid_SendRaidChat
extern "C" unsigned char g_0x008092d8;
extern "C" char g_0x00798560;   // passed_solo (EQMisc.h)

#include "StringTable.h"
#include "CEverQuest.h"


#include "CRaid.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
void CRaid::SendRaidChat(char* text)   // 0x0049e2e8
{
    char buf[0x840];
    if (!g_bNewUI)
        return;
    if (!IsInRaid()) { // 0x0049d260
        g_pEverQuest->dsp_chat(   // was CEverQuest_stub4 (4 args; the 0 was getString's) ; 0x00537f99
            g_pStringTable->getString(STR_YOU_CANNOT_SEND_CHAT_WITH_THE, 0), 0x147, 1);   // 0x007f9490; 0x00550efe
        return;
    }
    if (passed_solo)
        return;
    if (g_ChatDisabled)   // 0x007985f1
        return;
    if (passed_tutorial)
        return;
    build_token_string_PARAM((char*)(buf), (int)(STR_YOU_TELL_YOUR_RAID), text, 0, 0, 0, 0, 0, 0, 0, 0);
    g_pEverQuest->dsp_chat(buf, 0x147, 1); // 0x00537f99
    g_pEverQuest->SendNewText(0xF, 0, text); // 0x00538a4f
}
