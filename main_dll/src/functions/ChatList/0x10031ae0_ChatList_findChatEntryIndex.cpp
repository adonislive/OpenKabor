#include <wchar.h>
#include "ChatList.h"

// 0x10031ae0 -- the place of a name, -1 when it isn't there; capitals don't matter. An empty name finds the first free place
short ChatList::findChatEntryIndex(const wchar_t *name)
{
    for (int i = 0; i < 100; i++) {
        if (wcsicmp(names[i], name) == 0)
            return i;
    }
    return -1;
}
