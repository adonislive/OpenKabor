// Command wrappers - all forward arg2 to CEverQuest method via global


// 0x004f491e /who
#include "CEverQuest.h"
extern "C" void __cdecl do_who(EQPlayer* unused, char* arg) {   // 0x004f491e
    g_pEverQuest->Who(arg); // 0x0052f614
}
