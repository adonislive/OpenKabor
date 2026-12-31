
// 0x004f5a2c /time
#include "CEverQuest.h"
class EQPlayer;   // Mac / PPC parameter type of do_time
// 0x004f5a2c
void do_time(EQPlayer* entity, char*) {
    g_pEverQuest->WhatTimeIsIt(); // 0x005471ae
}
