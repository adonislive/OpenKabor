#include "CEverQuest.h"
extern "C" void __cdecl do_guildsay(EQPlayer* u, char* a) { g_pEverQuest->GuildSay(a); } // 0x004f4bd1; 0x0052f572
