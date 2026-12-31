#include "CStmlWnd.h"

// 0x00588dd0 CStmlWnd::SetWindowTextA (Mac, MMOBUGS SetWindowTextA(CXStr); slot 59; was ours, incrementReferenceAndProcessText):
// CXWnd's 0x00402377
#include "Interlocked.h"

#include "CXStr.h"


#pragma optimize("t", on)
void CStmlWnd::SetWindowTextA(CXStr name)   // 0x00588dd0
{
    CXWnd::SetWindowTextA(*(CXStr*)&((*(CXStr*)&name)));   // 0x00402377 (the base-class member, called directly)
}
#pragma optimize("", on)
