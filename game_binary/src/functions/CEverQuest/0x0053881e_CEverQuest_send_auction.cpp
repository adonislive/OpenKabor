#include "EQ_CharCreateS.h"
#include "StringTable.h"   // the constants this file now names
#include "EQ_CharSelS.h"
#include "EQ_PC.h"
extern "C" unsigned char g_0x007985f0[];   // container of the data around 0x007985f0
#include <string.h>  // strcpy (the real C runtime header)

// 0x0053881e CEverQuest::send_auction
extern "C" char g_0x00798560;   // passed_solo (EQMisc.h)

#include "CEverQuest.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
void CEverQuest::send_auction()   // 0x0053881e
{
    char formattedMsg[2112];
    char inputCopy[2112];
    if ((g_pCharCreateS || g_pCharSelS) && g_pEverQuest->GameState != 5) return;
    {
        if (passed_solo) return;
        if g_ChatDisabled return;   // 0x007985f1
        if (passed_tutorial) return;
        if (!g_pCharInfo) return;
        SendNewText(4, 0, InputBuffer);
        strcpy(inputCopy, InputBuffer);  // 0x005c63c0
        DoPercentConvert(inputCopy, 1);
        build_token_string_PARAM((char*)(formattedMsg), (int)(STR_YOU_AUCTION), (char*)(inputCopy), 0, 0, 0, 0, 0, 0, 0, 0);
        dsp_chat(formattedMsg, 0x138, 1);
    }
}
