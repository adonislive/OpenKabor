
// 0x004f492e /motd

#include "CEverQuest.h"
#include "StringTable.h"   // the constants this file now names
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
extern "C" char g_0x00799788[];   // 0x00799788 (the block; uses below at offsets into it)

class EQPlayer;   // Mac / PPC parameter type of do_motd
// 0x004f492e
void do_motd(EQPlayer*, char*)
{
    char buf[0x400];
    build_token_string_PARAM((char*)(buf), (int)(STR_MESSAGE_OF_THE_DAY_COMMAND), (char*)((g_0x00799788 + 514)), 0, 0, 0, 0, 0, 0, 0, 0);   // 0x0079998a
    g_pEverQuest->dsp_chat(buf, 0xf, 1); // 0x00537f99
}
