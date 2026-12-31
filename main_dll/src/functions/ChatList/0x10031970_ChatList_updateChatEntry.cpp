#include <wchar.h>
#include "ChatList.h"

// 0x10031970 -- changes a room; a name or color of 0 leaves the old one, and flags and number stay
void ChatList::updateChatEntry(short index, const wchar_t *name, const wchar_t *color, int kind)
{
    if (name != 0)
        wcscpy(names[index], name);
    if (color != 0)
        wcscpy(colors[index], color);
    kinds[index] = kind;
}
