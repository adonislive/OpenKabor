#include "EQ_CharCreateS.h"
#include "StringTable.h"   // the constants this file now names
#include "EQ_CharSelS.h"

// 0x0053685c CEverQuest::send_petition
extern "C" char g_0x00798560;   // passed_solo (EQMisc.h)
int __cdecl UserPetitions(char* text);   // definer's C++ declaration; 0x004ef3f7

#include "CEverQuest.h"

#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
void CEverQuest::send_petition()   // 0x0053685c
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
        UserPetitions(InputBuffer);   // 0x004ef3f7
        char buf[2112];
        build_token_string_PARAM((char*)(buf), (int)(STR_YOU_PETITION), (char*)(InputBuffer), 0, 0, 0, 0, 0, 0, 0, 0);
        dsp_chat(buf, 0, 1);
    }
}
