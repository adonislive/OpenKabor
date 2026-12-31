#include <string.h>
#include "ItemList.h"

// 0x100314b0 -- adds a copy of a text to the choices and returns how many there are now, 0 when there is no memory. The room isn't checked; no caller
// adds more than it made room for
int RegisterEntry::addItemToList(const wchar_t *text)
{
    items[index] = _wcsdup(text);
    if (items[index] != 0)
        return ++index;
    return 0;
}
