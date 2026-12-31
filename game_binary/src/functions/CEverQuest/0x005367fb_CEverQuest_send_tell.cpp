#include "EQMisc.h"   // passed_solo, passed_tutorial, g_IsTrader
#include "EQPlayer.h"
extern "C" unsigned char g_0x007985f0[];   // container of the data around 0x007985f0

// 0x005367fb CEverQuest::send_tell
extern "C" char g_0x00798560;   // passed_solo (EQMisc.h)
extern "C" EQPlayer* __cdecl GetPlayerFromName(const char*);   // 0x005081db


#include "StringTable.h"



#include "CEverQuest.h"
void CEverQuest::send_tell(char* target, char* msg)   // 0x005367fb
{
    if (passed_solo) return;
    if (passed_tutorial) return;
    if (g_ChatDisabled) return;   // 0x007985f1
    if (GetPlayerFromName(target) == g_pSelf) {   // 0x005081db
        int text = (int)g_pStringTable->getString(STR_TALKING_TO_SELF, 0); // 0x007f9490; 0x00550efe
        dsp_chat((char*)(text));
    } else {
        SendNewText(7, target, msg);
    }
}
