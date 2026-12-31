#include <wchar.h>
#include "ChatList.h"
#include "Utf8.h"

// 0x100317c0 -- empties the list
void ChatList::clearChatData()
{
    for (int i = 0; i < 100; i++) {
        wcscpy(names[i], emptyWideText);   // 0x1005e12c
        wcscpy(colors[i], emptyWideText);   // 0x1005e12c
        kinds[i] = 0;
        flags[i] = 0;
        numbers[i] = 0;
    }
    count = 0;
    selected = -1;
    changed = true;
}
