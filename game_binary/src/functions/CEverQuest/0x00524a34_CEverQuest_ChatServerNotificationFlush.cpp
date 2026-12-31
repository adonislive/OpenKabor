#include <stdio.h>  // sprintf (the real C runtime header)
#include <string.h>  // strlen (the real C runtime header)

// 0x00524a34 CEverQuest::ChatServerNotificationFlush

#include "CEverQuest.h"
#pragma optimize("y", off)
extern "C" char strings_Join[];   // 0x00611eb8 (the block; uses below at offsets into it)
void CEverQuest::ChatServerNotificationFlush()   // 0x00524a34
{
    int i = 0;
    if (NotifyCount > 0) {
        char* nameBase = NotifyName;
        char buffer[2048];
        if (NotifyType != 0) {
            sprintf(buffer, "* %s has entered channel ", nameBase);  // 0x005c5f6c; 0x00611f08
        } else {
            sprintf(buffer, "* %s has left channel ", nameBase);  // 0x005c5f6c; 0x00611ef0
        }
        if (NotifyCount > 0) {
            do {
                if (i == 0) {
                    sprintf(buffer + strlen(buffer),  // 0x005c69d0; 0x005c5f6c
                        strings_Join + 48,   // 0x00611ee8
                        NotifyMessages[0],
                        NotifyChannels[0]);
                } else {
                    sprintf(buffer + strlen(buffer),  // 0x005c69d0; 0x005c5f6c
                        strings_Join + 40,   // 0x00611ee0
                        NotifyMessages[i],
                        NotifyChannels[i]);
                }
                i++;
            } while (i < NotifyCount);
        }
        this->dsp_chat(buffer, 0x122, 1); // 0x00537f99
        NotifyCount = 0;
        *nameBase = 0;
    }
}
#pragma optimize("", on)
