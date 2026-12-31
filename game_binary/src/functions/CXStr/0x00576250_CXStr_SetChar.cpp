
// 0x00576250 CXStr_SetChar

#include "CXStr.h"

#pragma optimize("t", on)
char CXStr::SetChar(long index, char value)   // 0x00576250
{
    if (!rep) {
        Assure(1, 0);
        if (!rep) return 0;
        *((char*)rep + 0x14) = 0;
    } else {
        AssureCopy();
    }

    int* r = (int*)rep;
    if (!r) return 0;
    if (index < 0) return 0;
    if (index >= *(int*)((char*)r + 0x8)) return 0;

    int enc = *(int*)((char*)r + 0xC);
    if (enc == 0) {
        *((char*)r + 0x14 + index) = value;
        return value;
    }
    if (enc != 1) return 0;
    if ((value & 0x80) == 0) {
        *(short*)((char*)r + 0x14 + index * 2) = (short)(signed char)value;
        return value;
    }
    return 0;
}
#pragma optimize("", on)
