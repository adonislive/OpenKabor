extern "C" unsigned char g_0x007985f0[];   // container of the data around 0x007985f0
#include <string.h>  // strcpy (the real C runtime header)

// 0x00538684 CEverQuest::send_gsay
extern "C" char g_0x0079140c[64];
extern "C" char g_0x00798560;   // passed_solo (EQMisc.h)

#include "CEverQuest.h"

#include "StringTable.h"

#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
void CEverQuest::send_gsay()   // 0x00538684
{
    char formattedMsg[2112];
    char inputCopy[2112];
    if (!g_GroupLeader[0]) {
        dsp_chat(
            (char*)(int)g_pStringTable->getString(STR_YOU_ARE_NOT_IN_A_GROUP, 0), 0x135, 1); // 0x007f9490; 0x00550efe
        return;
    }
    if (passed_solo) return;
    if g_ChatDisabled return;   // 0x007985f1
    if (passed_tutorial) return;
    strcpy(inputCopy, InputBuffer);  // 0x005c63c0
    DoPercentConvert(inputCopy, 1);
    build_token_string_PARAM((char*)(formattedMsg), (int)(STR_YOU_TELL_YOUR_PARTY), (char*)(inputCopy), 0, 0, 0, 0, 0, 0, 0, 0);
    dsp_chat(formattedMsg, 0x135, 1);
    SendNewText(2, 0, InputBuffer);
}
