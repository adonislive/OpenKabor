// 0x0055113f StringTable::addItem -- eqmac / MMOBUGS name; label was "StringTable_insertStringTableEntry"
// Source shape: n is read from Count after v, inside the if.
// on the shared StringTable.h (was local `StringTableEntry` / `StringTable::insertEntry(unsigned int*)`).
#include "StringTable.h"

int __cdecl ChatPrintf(const char* fmt, ...);   // definer's C++ declaration; 0x0052440d


void StringTable::addItem(StringItem* item)   // 0x0055113f
{
    checkAlloc();   // 0x00550ea6
    unsigned long v;
    int i = 0;
    int n;
    StringItem** ptr;
    if (Count > 0) {
        v = item->ID;
        n = Count;
        ptr = StringItems;
        for (; i < n; i++, ptr++) {
            if ((*ptr)->ID > v)
                goto found;
        }
    }

cleanup:
    {
        StringItem* old = StringItems[i];
        if (old) {
            old->~StringItem();   // 0x00550dc5
            ::operator delete(old);  // 0x005c63b3
        }
        StringItems[i] = item;
        Count++;
    }
    return;

found:
    if (StringItems[i]->ID == v) {
        ChatPrintf("StringTable ERROR: 2nd add of same ID (%d) ignored.\n", v);   // 0x0052440d; 0x00623150
        goto cleanup;
    }
    for (; n > i; n--) {
        StringItems[n] = StringItems[n - 1];
    }
    goto cleanup;
}
