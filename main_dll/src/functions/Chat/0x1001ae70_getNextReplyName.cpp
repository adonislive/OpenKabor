#include "Chat.h"

// 0x1001ae70 -- the names for the Tab key: from the last one back to the first, then the last again
wchar_t * __cdecl getNextReplyName()
{
    if (shownReplyName < 0)   // 0x10057fc8
        shownReplyName = lastReplyName;   // 0x10057fc8, 0x100633d6
    return replyNames[shownReplyName--];   // 0x10061ac8, 0x10057fc8
}
