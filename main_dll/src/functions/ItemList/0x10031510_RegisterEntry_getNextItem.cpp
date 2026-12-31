#include "ItemList.h"

// 0x10031510 -- the choice after the one asked for last. Mistake of the DLL: it doesn't check whether there is one
wchar_t *RegisterEntry::getNextItem()
{
    index++;
    return items[index];
}
