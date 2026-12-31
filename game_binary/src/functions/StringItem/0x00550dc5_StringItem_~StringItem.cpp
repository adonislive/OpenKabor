
// 0x00550dc5 StringItem::~StringItem -- MMOBUGS name; label was "StringTable_load_operator_delete"
// on the shared StringTable.h; the ~60 unused extern lines of the
// file were left out.
#include "StringTable.h"

StringItem::~StringItem()   // 0x00550dc5
{
    ::operator delete(String);  // 0x005c63b3
}
