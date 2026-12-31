#include "Chat.h"

// 0x1001ae50 -- who sent the last private message
wchar_t * __cdecl getLastReplyName()
{
    return replyNames[lastReplyName];   // 0x10061ac8, 0x100633d6
}
