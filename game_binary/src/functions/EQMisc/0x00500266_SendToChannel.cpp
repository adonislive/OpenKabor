#include <stdio.h>  // sprintf (the real C runtime header)

// 0x00500266 SendToChannel
// Mac __Z14_SendToChanneliPc, PPC _SendToChannel__FiPc (in this function's slot, between do_announce 0x00500221 and do_1
// 0x005002e7), spelled without their leading _, as HandleHitsMode 0x00500e56 is (with it the file would have __); ours was
// _SendToChannel (C name __SendToChannel). Zeal's wrapper for it is send_to_channel.

#include "CEverQuest.h"



extern "C" void __cdecl SendToChannel(int channelId, char* message)   // 0x00500266
{
    char formatted[2048];
    char usage[64];
    if (message != 0 && *message != 0) {
        sprintf(formatted, ";%d %s", channelId, message);  // 0x005c5f6c; 0x0060de2c
        g_pEverQuest->DoPercentConvert(formatted, 1); // 0x00538110
        g_pEverQuest->ChatServerMessage(formatted); // 0x00524de9
        return;
    }
    sprintf(usage, "Usage: /%d <msg>", channelId);  // 0x005c5f6c; 0x0060de18
    g_pEverQuest->dsp_chat(usage, 0x111, 1); // 0x00537f99
}
