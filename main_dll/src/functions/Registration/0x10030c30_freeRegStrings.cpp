#include "Account.h"

// 0x10030c30 -- frees the texts of s989reg.txt
void __cdecl freeRegStrings()
{
    delete regStrings;   // 0x102955a8
    regStrings = 0;   // 0x102955a8
}
