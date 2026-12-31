#include <stdio.h>  // vsprintf (the real C runtime header)

// 0x005a8e40 WARNING_MESSAGE (Mac's Error.cpp)
#include "CXStr.h"
typedef char* va_list;
#define va_start(ap, v) (ap = (va_list)&v + sizeof(v))

extern "C" CXStr g_strTraceMessage;   // 0x0080a0cc

#pragma optimize("t", on)
void __cdecl WARNING_MESSAGE(const char* format, ...)   // 0x005a8e40
{
    char buffer[0x4000];
    va_list args;
    va_start(args, format);
    vsprintf(buffer, format, args);  // 0x005ca003
    g_strTraceMessage += "Warning: ";   // 0x0080a0cc; 0x00577310; 0x0062b5d4
    g_strTraceMessage += buffer;   // 0x0080a0cc; 0x00577310
}
#pragma optimize("", on)
