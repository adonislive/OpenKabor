#include <string.h>  // strcpy (the real C runtime header)

#include "CEverQuest.h"

class EQPlayer;   // Mac / PPC parameter type of do_shout
// 0x004f82c9 /shout
void do_shout(EQPlayer* unused, char* msg)
{
    strcpy(g_pEverQuest->InputBuffer, msg);  // 0x005c63c0
    g_pEverQuest->send_shout(); // 0x00538763
}
