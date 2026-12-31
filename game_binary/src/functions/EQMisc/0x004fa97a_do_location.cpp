
// 0x004fa97a /location

#include <stdio.h>  // sprintf (the real C runtime header)
#include "StringTable.h"   // the constants this file now names

#include "EQPlayer.h"

#include "CEverQuest.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
extern "C" char strings_DISCONNECTINGQuitCommandReceived[];   // 0x0060caec (the block; uses below at offsets into it)
extern "C" char g_0x00806154[];   // 0x00806154
extern "C" char g_0x008060f4[];   // 0x008060f4
extern "C" char g_0x008060d4[];   // 0x008060d4


class EQPlayer;   // Mac / PPC parameter type of do_location
// 0x004fa97a
void do_location(EQPlayer* c, char*)
{
    char msg[200];
    const char* fmt = strings_DISCONNECTINGQuitCommandReceived + 44;   // 0x0060cb18
    char* buf1 = g_0x00806154;   // 0x00806154
    char* buf2 = g_0x008060d4;   // 0x008060d4
    char* buf3 = g_0x008060f4;   // 0x008060f4
    sprintf(buf1, fmt, (double)c->Y);  // 0x005c5f6c
    sprintf(buf2, fmt, (double)c->X);  // 0x005c5f6c
    sprintf(buf3, fmt, (double)c->Z);  // 0x005c5f6c
    build_token_string_PARAM((char*)(msg), (int)(STR_YOUR_LOCATION_IS), buf1, buf2, buf3, 0, 0, 0, 0, 0, 0);
    g_pEverQuest->dsp_chat(msg);  // 0x005380fd (0x00809478)
}
