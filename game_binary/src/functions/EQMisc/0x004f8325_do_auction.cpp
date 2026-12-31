
// 0x004f8325 do_auction
// Mac __Z10do_auctionP8EQPlayerPc, PPC do_auction__FP8EQPlayerPc; the old label was _auction (the slash command).
#include <string.h>  // strcpy (the real C runtime header)

#include "CEverQuest.h"

extern "C" void __cdecl do_auction(EQPlayer* unused, char* msg)   // 0x004f8325
{
    strcpy(g_pEverQuest->InputBuffer, msg);  // 0x005c63c0
    g_pEverQuest->send_auction(); // 0x0053881e
}
