#include "EQ_CharCreateS.h"
#include "EQ_CharSelS.h"
extern "C" unsigned char g_0x007985f0[];   // container of the data around 0x007985f0
#include <string.h>  // strcpy (the real C runtime header)
extern int g_0x0079975c; // best guess: g_zoneWeatherType

// 0x005388e5 CEverQuest::send_ooc
extern "C" char g_0x00798560;   // passed_solo (EQMisc.h)

#include "CEverQuest.h"

#include "StringTable.h"

#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
void CEverQuest::send_ooc()   // 0x005388e5
{
    char formattedMsg[2112];
    char inputCopy[2112];
    if (g_pCharCreateS || g_pCharSelS) {
        if (g_pEverQuest->GameState != 5) return;
    }
    {
        if (passed_solo) return;
        if g_ChatDisabled return;   // 0x007985f1
        if (passed_tutorial) return;
        if (g_0x0079975c) {
            dsp_chat(
                (char*)(int)g_pStringTable->getString(STR_THIS_CHAT_COMMAND_NO_LONGER_FUNCTIONS, 0), 0xd, 1); // 0x007f9490; 0x00550efe
            return;
        }
        SendNewText(5, 0, InputBuffer);
        strcpy(inputCopy, InputBuffer);  // 0x005c63c0
        DoPercentConvert(inputCopy, 1);
        build_token_string_PARAM((char*)(formattedMsg), (int)(STR_YOU_SAY_OUT_OF_CHARACTER), (char*)(inputCopy), 0, 0, 0, 0, 0, 0, 0, 0);
        dsp_chat(formattedMsg, 0x137, 1);
    }
}
