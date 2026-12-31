#include "EQPlayer.h"

// 0x004f9062 /private
#include <string.h>  // strcpy (the real C runtime header)
#include "CEverQuest.h"

class EQPlayer;   // Mac / PPC parameter type of do_private
// 0x004f9062
void do_private(EQPlayer* unused, char* message)
{
    if ((char)g_pSelf->IsGameMaster != 0) {
        strcpy(g_pEverQuest->InputBuffer, message);  // 0x005c63c0
        g_pEverQuest->send_private(); // 0x005368d9
    }
}
