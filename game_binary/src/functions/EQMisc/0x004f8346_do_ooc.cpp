
// 0x004f8346 do_ooc
// Mac __Z6do_oocP8EQPlayerPc, PPC do_ooc__FP8EQPlayerPc; the old label was _ooc (the slash command).
#include <string.h>  // strcpy (the real C runtime header)

#include "CEverQuest.h"

extern "C" void __cdecl do_ooc(EQPlayer* unused, char* msg)   // 0x004f8346
{
    strcpy(g_pEverQuest->InputBuffer, msg);  // 0x005c63c0
    g_pEverQuest->send_ooc(); // 0x005388e5
}
