
// 0x00550ea6 StringTable::checkAlloc -- MMOBUGS name (private); label was "StringTable_StringTable"
// on the shared StringTable.h.
#include <string.h>  // memset (the real C runtime header)
#include "StringTable.h"


void StringTable::checkAlloc()   // 0x00550ea6
{
    if (Count == Size) {
        Size += 0x400;
        StringItem** newBuf = (StringItem**)::operator new(Size * 4);  // 0x005c675d
        memset(newBuf, 0, Size * 4);  // 0x005c6810
        for (int i = 0; i < Count; i++) {
            newBuf[i] = StringItems[i];
        }
        if (StringItems)
            ::operator delete(StringItems);  // 0x005c63b3
        StringItems = newBuf;
    }
}
