// COMPILE_FLAGS: /Og /Ot /Ob2 /EHs
#include "Interlocked.h"

#pragma optimize("s", on)   // CXStr's inline members defined /Os: its out-of-line ~CXStr / copy ctor are the binary's (CXStr checklist item 15)
#include "CXStr.h"
extern "C" char string_06X[];   // 0x0062aa40
#pragma optimize("", on)     // back to this file's /Og /Ot
#include "CStmlWnd.h"

// 0x00581440 CStmlWnd::MakeStmlColorTag (MMOBUGS static CXStr MakeStmlColorTag(unsigned long); Mac the same parameter)
CXStr CStmlWnd::MakeStmlColorTag(unsigned long color) {   // 0x00581440
    CXStr local;
    int masked = color & 0x00FFFFFF;
    ((CXStr*)((void*)&local))->PrintString(string_06X, masked);   // 0x0062aa40
    return local;
}
