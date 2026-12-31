
// 0x0049ce1d Util_AllocateString
// cdecl, 1 arg: (char* str)
// Calls strlen, malloc(len+1), strcpy, returns malloc'd copy
// ============================================================

#include <string.h>  // strcpy, strlen (the real C runtime header)
extern "C" char* __cdecl Util_AllocateString(const char* str)   // 0x0049ce1d
{
    int len = strlen(str);  // 0x005c69d0
    char* buf = (char*)::operator new(len + 1);  // 0x005c675d
    strcpy(buf, str);  // 0x005c63c0
    return buf;
}
