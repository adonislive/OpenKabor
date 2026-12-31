
// 0x00550e69 StringTable::~StringTable
// on the shared StringTable.h.
#include "StringTable.h"

#pragma optimize("s", on)

StringTable::~StringTable()   // 0x00550e69
{
    for (int i = 0; i < Count; i++) {
        StringItem* entry = StringItems[i];
        if (entry) {
            delete entry;   // StringItem::~StringItem 0x00550dc5
        }
    }
    ::operator delete(StringItems);
    Count = 0;
    Size = 0;
}
