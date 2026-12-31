#include "ItemList.h"

// 0x100317b0 -- the entry with this number, counted from 0
RegisterEntry *RegStrings::getEntry(int id)
{
    index = id;
    return entries[id];
}
