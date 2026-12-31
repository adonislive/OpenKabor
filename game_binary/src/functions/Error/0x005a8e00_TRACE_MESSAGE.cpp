// 0x005a8e00 TRACE_MESSAGE (Mac's Error.cpp)
#include <stdio.h>  // vsprintf (the real C runtime header)
#pragma optimize("t", on)

#include "CXStr.h"

extern "C" CXStr g_strTraceMessage;   // 0x0080a0cc

void __cdecl TRACE_MESSAGE(const char* fmt, ...)   // 0x005a8e00 (Mac's form)
{
    char buf[0x4000];
    vsprintf(buf, fmt, (char*)&fmt + 4);  // 0x005ca003
    g_strTraceMessage += buf;   // 0x0080a0cc; 0x00577310
}
#pragma optimize("", on)
