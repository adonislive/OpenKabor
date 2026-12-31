#include "CXStr.h"
// 0x00577310 CXStr::operator+=(const char*) (Mac / PPC)

extern "C" void* __cdecl memmove(void*, const void*, unsigned int);  // 0x005c7db0 _memmove (the library_names.h prototype)
extern "C" unsigned int __cdecl strlen(const char*);
#pragma intrinsic(strlen)

#pragma optimize("t", on)

void CXStr::operator+=(const char* str) {   // 0x00577310
    if (!str)
        return;

    int strLen = strlen(str);
    if (strLen == 0)
        return;

    int curLen = rep ? *(int*)((char*)rep + 8) : 0;
    int encoding = GetEncoding();
    Assure(curLen + strLen + 1, encoding);

    if (!rep)
        return;

    int enc = *(int*)((char*)rep + 0x0c);
    if (enc == 0) {
        memmove((char*)rep + 0x14 + *(int*)((char*)rep + 8), str, strLen + 1);  // 0x005c7db0
        *(int*)((char*)rep + 8) += strLen;
        return;
    }

    if (enc != 1)
        return;

    {
        CXStr temp(str);
        temp.SetEncoding(1); // 0x00577e50
        int* tempRep = (int*)temp.rep;
        int tempLen = *(int*)((char*)tempRep + 8);
        memmove((char*)rep + 0x14 + *(int*)((char*)rep + 8) * 2,  // 0x005c7db0
                      (char*)tempRep + 0x14,
                      tempLen * 2 + 2);
        rep = *(int*)this;
        *(int*)((char*)rep + 8) += *(int*)((char*)temp.rep + 8);
    }
}

#pragma optimize("", on)
