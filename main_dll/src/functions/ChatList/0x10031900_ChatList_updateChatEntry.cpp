#include <wchar.h>
#include "ChatList.h"

// 0x10031900 -- changes an entry; a name or color of 0 leaves the old one
void ChatList::updateChatEntry(short index, const wchar_t *name, const wchar_t *color, int kind, int flag, int number)
{
    if (name != 0)
        wcscpy(names[index], name);
    if (color != 0)
        wcscpy(colors[index], color);
    kinds[index] = kind;
    flags[index] = flag;
    numbers[index] = number;
}
