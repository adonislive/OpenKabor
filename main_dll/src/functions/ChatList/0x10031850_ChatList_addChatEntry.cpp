#include <wchar.h>
#include "ChatList.h"

// 0x10031850 -- adds an entry and returns its place. A full list takes nothing and returns 100. Mistake of the DLL: a server's name of 64 characters or
// more runs into the next one's place
unsigned short ChatList::addChatEntry(const wchar_t *name, const wchar_t *color, int kind, int flag, int number)
{
    if (count == 100)
        return count;
    if (name != 0)
        wcscpy(names[count], name);
    if (color != 0)
        wcscpy(colors[count], color);
    kinds[count] = kind;
    flags[count] = flag;
    numbers[count] = number;
    changed = true;
    return count++;
}
