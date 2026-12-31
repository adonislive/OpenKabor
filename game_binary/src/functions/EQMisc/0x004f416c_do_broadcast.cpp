// 0x004f416c do_broadcast
// Mac __Z12do_broadcastP8EQPlayerPc, PPC do_broadcast__FP8EQPlayerPc; the old label was an address placeholder.
// /broadcast, frameless __cdecl: it copies the input into CEverQuest::InputBuffer (+0x175fc) and tail-calls
// CEverQuest::send_broadcast 0x005384f1.

#include <string.h>  // strcpy (the real C runtime header)


#include "CEverQuest.h"

class EQPlayer;   // Mac / PPC parameter type of do_broadcast
// 0x004f416c
void do_broadcast(EQPlayer* unused, char* commandInput)
{
    strcpy(g_pEverQuest->InputBuffer, commandInput);  // 0x005c63c0
    g_pEverQuest->send_broadcast(); // 0x005384f1
}
