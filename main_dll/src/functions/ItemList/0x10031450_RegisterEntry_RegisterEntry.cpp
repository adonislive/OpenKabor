#include <stdlib.h>
#include <string.h>
#include "ItemList.h"

// 0x10031450 -- the constructor: an entry without choices, with room for size of them
RegisterEntry::RegisterEntry(const wchar_t *name, int size)
{
    this->name = _wcsdup(name);
    this->size = size;
    items = (wchar_t **)malloc(size * sizeof(wchar_t *));
    memset(items, 0, size * sizeof(wchar_t *));
    index = 0;
}
