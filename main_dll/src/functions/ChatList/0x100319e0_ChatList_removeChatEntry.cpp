#include <wchar.h>
#include "ChatList.h"
#include "Utf8.h"

// 0x100319e0 -- takes an entry out; those after it move up
void ChatList::removeChatEntry(short index)
{
    for (int i = index + 1; i < 100; i++) {
        wcscpy(names[i - 1], names[i]);
        wcscpy(colors[i - 1], colors[i]);
        kinds[i - 1] = kinds[i];
        flags[i - 1] = flags[i];
        numbers[i - 1] = numbers[i];
    }
    wcscpy(names[count - 1], emptyWideText);   // 0x1005e12c
    wcscpy(colors[count - 1], emptyWideText);   // 0x1005e12c
    kinds[count - 1] = 0;
    flags[count - 1] = 0;
    numbers[count - 1] = 0;
    count--;
    changed = true;
}
