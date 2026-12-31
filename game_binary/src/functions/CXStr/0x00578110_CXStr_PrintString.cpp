// 0x00578110 CXStr_PrintString
// __cdecl varargs function: int PrintString(CXStr*, const char* fmt, ...)
// Uses alloca(0x8000) for buffer, vsprintf, then copies result to CXStr
#include <stdio.h>  // vsprintf (the real C runtime header)
#pragma optimize("t", on)

extern "C" void* __cdecl memcpy(void*, const void*, unsigned int);

#include "CXStr.h"

#pragma intrinsic(memcpy)

int CXStr::PrintString(const char* fmt, ...)   // 0x00578110
{
    char buf[0x8000];
    int len = vsprintf(buf, fmt, (char*)(&fmt + 1));  // 0x005ca003
    if (len > 0) {
        Assure(len + 1, 0);
        if (!rep) return -1;
        ((int*)rep)[2] = len;
        memcpy((char*)rep + 0x14, buf, len);
        *((char*)rep + 0x14 + len) = 0;
        return len;
    }
    if (rep) {
        FreeRep(rep);
    }
    rep = 0;
    return len;
}

#pragma optimize("", on)
