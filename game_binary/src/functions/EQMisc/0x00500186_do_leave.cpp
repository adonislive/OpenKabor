
// 0x00500186 /leave

extern "C" int __cdecl sprintf(char*, const char*, ...);

#include "CEverQuest.h"
extern "C" char strings_Leave[];   // 0x0060ddc8

class EQPlayer;   // Mac / PPC parameter type of do_leave
// 0x00500186
void do_leave(EQPlayer* unused, char* channel_name)
{
    char buffer[0x400];
    if (channel_name && *channel_name) {
        sprintf(buffer, strings_Leave + 8, channel_name);   // 0x0060ddd0
        g_pEverQuest->ChatServerMessage(buffer); // 0x00524de9
    } else {
        g_pEverQuest->ChatServerMessage(strings_Leave); // 0x00524de9; 0x0060ddc8
    }
}
