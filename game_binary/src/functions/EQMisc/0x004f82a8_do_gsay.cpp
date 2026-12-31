
// 0x004f82a8 do_gsay
// Mac __Z7do_gsayP8EQPlayerPc, PPC do_gsay__FP8EQPlayerPc; the old label was "/gsay + 0x004f82c9 /shout" (do_shout 0x004f82c9
// has its own file).
#include <string.h>  // strcpy (the real C runtime header)

#include "CEverQuest.h"


// 0x004f82a8 /gsay
extern "C" void __cdecl do_gsay(EQPlayer* unused, char* msg)   // 0x004f82a8
{
    strcpy(g_pEverQuest->InputBuffer, msg);  // 0x005c63c0
    g_pEverQuest->send_gsay(); // 0x00538684
}
