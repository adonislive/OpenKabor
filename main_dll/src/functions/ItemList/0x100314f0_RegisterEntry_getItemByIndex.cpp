#include "ItemList.h"

// 0x100314f0 -- the choice with this number, counted from 0
wchar_t *RegisterEntry::getItemByIndex(int index)
{
    this->index = index;
    return items[index];
}
