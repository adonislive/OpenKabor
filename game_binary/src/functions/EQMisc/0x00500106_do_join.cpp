#include <stdio.h>  // sprintf (the real C runtime header)

// 0x00500106 /join
// __cdecl, 2 params: unused, channel_name



#include "CEverQuest.h"

class EQPlayer;   // Mac / PPC parameter type of do_join
// 0x00500106
void do_join(EQPlayer* unused, char* channelName)
{
    char buffer[0x400];

    if (channelName != 0 && *channelName != 0) {
        sprintf(buffer, ";join %s", channelName);  // 0x005c5f6c; 0x0060ddbc
        g_pEverQuest->ChatServerMessage(buffer); // 0x00524de9
        return;
    }

    int color = 0x111;
    g_pEverQuest->dsp_chat("Usage: /join <channel name>", color, 1); // 0x00537f99; 0x0060dda0
    g_pEverQuest->dsp_chat("   or  /join <channel name>:<password>", color, 1); // 0x00537f99; 0x0060dd78
    g_pEverQuest->dsp_chat("You can also specify multiple channels using commas (e.g. /join <channel name>,<channel name>).", color, 1); // 0x00537f99; 0x0060dd18
}
