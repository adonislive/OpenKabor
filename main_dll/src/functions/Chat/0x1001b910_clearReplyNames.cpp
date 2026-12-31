#include "Chat.h"

// 0x1001b910 -- forgets who sent private messages
void __cdecl clearReplyNames()
{
    int i;

    for (i = 0; i < 10; i++)
        wcscpy(replyNames[i], emptyWideText);   // 0x10061ac8, 0x1005e12c
    replyNameCount = 0;   // 0x100633d4
    lastReplyName = 0;   // 0x100633d6
}
