// 0x00581520 CStmlWnd::MakeWndNotificationTag (MMOBUGS static; Mac the same parameters)
// static CXStr CStmlWnd::MakeWndNotificationTag(unsigned int, CXStr, CXStr)
// __cdecl, returns CXStr by value (through the hidden result pointer), 2 by-value CXStr params.
// CXStr builder via operator+= chain + PrintString 0x00578110 temp + SEH unwind + the returned copy's reference count increment.
#include "Interlocked.h"

#include "CXStr.h"
#include "CStmlWnd.h"

#pragma optimize("t", on)
CXStr CStmlWnd::MakeWndNotificationTag(unsigned int a, CXStr b, CXStr c)   // 0x00581520
{
    CXStr result;
    CXStr temp;
    ((CXStr*)(&result))->operator+=("<a WndNotify=\""); // 0x00577310; 0x0062aa58
    ((CXStr*)(&temp))->PrintString("%d,", a); // 0x00578110; 0x0062aa54
    ((CXStr*)(&result))->operator+=(*(CXStr*)(&temp)); // 0x005770d0
    ((CXStr*)(&result))->operator+=(*(CXStr*)(&c)); // 0x005770d0
    ((CXStr*)(&result))->operator+=("\">"); // 0x00577310; 0x0062aa48
    ((CXStr*)(&result))->operator+=(*(CXStr*)(&b)); // 0x005770d0
    ((CXStr*)(&result))->operator+=("</a>"); // 0x00577310; 0x0062aa4c
    return result;
}
#pragma optimize("", on)
