
// 0x004f8eb7 do_split
// Mac __Z8do_splitP8EQPlayerPc, PPC do_split__FP8EQPlayerPc. The old label was "trampoline (16B parent -- do_split
// @0x004f8ec1 is the LAST 6 bytes)", with a byte listing: ours is the whole 16 bytes at 0x004f8eb7 (do_keys 0x004f8ec7
// starts right after it), and 0x004f8ec1 is inside it.


#include "CEverQuest.h"

class EQPlayer;   // Mac / PPC parameter type of do_split
// 0x004f8eb7
void do_split(EQPlayer* unused, char* commandArgs)
{
    g_pEverQuest->DoSplit(commandArgs); // 0x00537476
}
