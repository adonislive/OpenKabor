
// 0x00550e4e StringTable::StringTable
// on the shared StringTable.h.
#include "StringTable.h"

StringTable::StringTable()   // 0x00550e4e
{
    Size = 0;
    Count = 0;
    StringItems = 0;
    checkAlloc();   // 0x00550ea6
    Unknown0x0c = 0;
}
