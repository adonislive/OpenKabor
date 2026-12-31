#include "EQ_CharCreateS.h"
#include "StringTable.h"   // the constants this file now names
#include "EQ_CharSelS.h"
extern "C" unsigned char g_0x007985f0[];   // container of the data around 0x007985f0
#include <string.h>  // strcpy (the real C runtime header)

// 0x00538763 CEverQuest::send_shout
extern "C" char g_0x00798560;   // passed_solo (EQMisc.h)

#include "CEverQuest.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
void CEverQuest::send_shout()   // 0x00538763
{
    char buf[2112];
    char buf2[2112];
    if ((g_pCharCreateS || g_pCharSelS) && g_pEverQuest->GameState != 5) return;
    {
        if (passed_solo) return;
        if g_ChatDisabled return;   // 0x007985f1
        if (passed_tutorial) return;
        SendNewText(3, 0, InputBuffer);
        strcpy(buf, InputBuffer);  // 0x005c63c0
        DoPercentConvert(buf, 1);
        build_token_string_PARAM((char*)(buf2), (int)(STR_YOU_SHOUT), (char*)(buf), 0, 0, 0, 0, 0, 0, 0, 0);
        dsp_chat(buf2, 0x139, 1);
    }
}
