#include <string.h>  // strcpy, _stricmp (the real C runtime header)
#include "UdpMisc.h"

// 0x0052498e CEverQuest::ChatServerNotificationAdd

#include "CEverQuest.h"

#pragma optimize("y", off)
// Left on purpose (measured): notifTypeArg (join 1 / leave 0) stays char though Mac and PPC give bool; as bool this
// function is 6 bytes longer (the link was 0 of 4).
void CEverQuest::ChatServerNotificationAdd(char notifTypeArg, char* senderName, char* message, int channelId)   // 0x0052498e
{
    if (NotifyType != notifTypeArg || _stricmp(NotifyName, senderName) != 0 || NotifyCount > 0xa) {  // 0x005ca3d0
        ChatServerNotificationFlush();
    }
    if (BeingIgnored(senderName)) return;
    {
        __int64 ts = UdpLibrary::UdpMisc::Clock();
        NotifyTime = ts;
    }
    strcpy(NotifyName, senderName);  // 0x005c63c0
    int count = NotifyCount;
    NotifyType = notifTypeArg;
    strcpy(NotifyMessages[count], message);  // 0x005c63c0
    NotifyChannels[NotifyCount] = channelId;   // at a count of 10 this writes past NotifyMessages / NotifyChannels, as eqgame does (Add flushes only above 10)
    NotifyCount++;
}
#pragma optimize("y", on)
