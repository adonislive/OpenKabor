#include "CEverQuest.h"

// 0x004f69f5 /adriver and /sdriver (the command table hands both to it, CEverQuest_data.cpp): not an emote, though it sits
// among them in eqgame, Mac and PPC; it calls CEverQuest::GetSndDriver 0x0054570c.
class EQPlayer;   // Mac / PPC parameter type of do_adriver
// 0x004f69f5
void do_adriver(EQPlayer*, char*) {
    g_pEverQuest->GetSndDriver(); // 0x0054570c
}
