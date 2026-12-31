#include <stdio.h>  // sprintf (the real C runtime header)
extern char* g_0x00622f08; // ptr to "ERROR: String not found."
extern char g_0x00805cb4; // error string buffer

// 0x00550efe StringTable::getString
// member function, ECX=this, RET 8 (2 stack args)

#include "StringTable.h"


char* StringTable::getString(unsigned long id, bool* found)   // 0x00550efe
{
    StringItem* entry = findItem(id, 0, Count);   // 0x00550f4f
    if (entry) {
        if (found)
            *found = 1;
        return entry->String;
    }
    sprintf(&g_0x00805cb4, "%s (%d)",g_0x00622f08, id);  // 0x005c5f6c; 0x00623068
    if (found)
        *found = 0;
    return &g_0x00805cb4;
}
