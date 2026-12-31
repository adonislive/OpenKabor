#include <stdio.h>  // sprintf (the real C runtime header)
#include <string.h>  // strchr (the real C runtime header)

// 0x004f85c1 /reply
// __cdecl, 2 params

extern "C" char g_0x007ce45c[50][64];   // g_LastTell



#include "StringTable.h"


#include "CEverQuest.h"
#include "EQMisc.h"   // g_LastTell

class EQPlayer;   // Mac / PPC parameter type of do_reply
// 0x004f85c1
void do_reply(EQPlayer* unused, char* messageText)
{
    char buffer[0x800];

    if (g_LastTell[0][0] == 0) {
        char* msg = g_pStringTable->getString(STR_YOU_HAVE_NOT_RECEIVED_ANY_TELLS, 0); // 0x007f9490; 0x00550efe
        g_pEverQuest->dsp_chat(msg); // 0x005380fd
    } else {
        char* name = g_LastTell[0];
        char* dot = (char*)strchr(name, '.');  // 0x005c7cf0
        if (dot != 0) {
            sprintf(buffer, ";tell %s %s", name, messageText);  // 0x005c5f6c; 0x0060c97c
            g_pEverQuest->DoPercentConvert(buffer, 1); // 0x00538110
            g_pEverQuest->ChatServerMessage(buffer); // 0x00524de9
        } else {
            g_pEverQuest->send_tell(name, messageText); // 0x005367fb
        }
    }
}
