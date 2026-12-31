#pragma optimize("t", on)

extern "C" unsigned int __cdecl strlen(const char*);
extern "C" void* __cdecl memcpy(void*, const void*, unsigned int);
extern "C" int __cdecl sprintf(char*, const char*, ...);

#pragma intrinsic(strlen, memcpy)

#include "CXStr.h"

CXStr::CXStr(int value, int targetLen, char padChar) {   // 0x005760a0
    char buf[32];
    sprintf(buf, "%d", value);   // 0x005fb348
    int len = strlen(buf);
    rep = 0;
    Assure(len + 1, 0);
    if (rep) {
        ((int*)rep)[2] = len;
        if (len > 0) {
            memcpy((char*)rep + 0x14, buf, len + 1);
        } else {
            *((char*)rep + 0x14) = 0;
        }
    }
    while (1) {
        int curLen;
        if (rep) {
            curLen = ((int*)rep)[2];
        } else {
            curLen = 0;
        }
        if (curLen >= targetLen) break;
        Insert(0, (char)(padChar));
    }
}

#pragma optimize("", on)
