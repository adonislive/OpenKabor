
// 0x0041bb27 compareFileEntries
// qsort callback: sorts '[' bracket entries before others, then case-insensitive

#include "CXStr.h"
#include <string.h>  // _wcsicmp (the real C runtime header)

int __cdecl compareFileEntries(int* firstEntry, int* secondEntry)   // 0x0041bb27
{
    CXStr* first = (CXStr*)*firstEntry;
    CXStr* second = (CXStr*)*secondEntry;
    short* str1 = (short*)first->operator unsigned short*();
    short* str2 = (short*)second->operator unsigned short*();

    if (*str1 == 0x5b) {
        if (*str2 != 0x5b)
            return -1;
    } else if (*str2 == 0x5b) {
        return 1;
    }

    return _wcsicmp((const wchar_t *)(str1), (const wchar_t *)(str2));  // 0x005c71e2
}
