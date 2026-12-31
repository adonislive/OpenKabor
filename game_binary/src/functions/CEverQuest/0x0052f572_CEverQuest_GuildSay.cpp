#include "EQ_PC.h"
extern "C" unsigned char g_0x007985f0[];   // container of the data around 0x007985f0

// 0x0052f572 CEverQuest::GuildSay

extern "C" char g_0x00798560;   // passed_solo (EQMisc.h)




#include "StringTable.h"


#pragma optimize("y", off)
#include "CEverQuest.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
void CEverQuest::GuildSay(char* message)   // 0x0052f572
{
    char formattedMessage[1024];
    if (passed_solo || passed_tutorial || g_ChatDisabled)   // 0x007985f1
        return;
    if (g_pCharInfo->GuildId == -1) {
        dsp_chat(
            (char*)(int)g_pStringTable->getString(STR_GUILD_NOT_MEMBER, 0), 0x136, 1); // 0x007f9490; 0x00550efe
    } else {
        build_token_string_PARAM((char*)(formattedMessage), (int)(STR_YOU_SAY_TO_YOUR_GUILD), message, 0, 0, 0, 0, 0, 0, 0, 0);
        dsp_chat(formattedMessage, 0x136, 1);
        SendNewText(0, 0, message);
    }
}
#pragma optimize("y", on)
