#include "CXStr.h"   // first, before any optimize pragma: CXStr's out-of-line ~CXStr / copy ctor take the binary's /Os forms (CXStr checklist item 15)

// 0x00570320 CSidlScreenWnd_GetChildItem
// Source shape: an explicit inline copy ctor with LOCK INC + an inline dtor
#include "Interlocked.h"

#pragma optimize("ty", on)
#pragma optimize("y", off)

extern "C" int __cdecl sprintf(char*, const char*, ...);
extern "C" void __cdecl LogUIError(const char*);   // 0x00435eae



#include "CSidlScreenWnd.h"

int CSidlScreenWnd::GetChildItem(CXStr name) const   // 0x00570320; the return stays int: MMOBUGS's CXWnd* builds 0 of 4
{
    int result = (int)CXWnd::GetChildItem(name); // 0x00575530
    if (!result) {
        ((CSidlScreenWnd*)this)->ValidCXWnd = 0;   // a const member function: its one write goes through this, cast back
        char buffer[512];
        sprintf(buffer, "Error: Could not find child %s in window %s\n",name.operator char*(), ((CXStr*)&SidlScreen)->operator char*());   // 0x0062a7cc
        LogUIError(buffer);   // 0x00435eae
    }
    return result;
}
