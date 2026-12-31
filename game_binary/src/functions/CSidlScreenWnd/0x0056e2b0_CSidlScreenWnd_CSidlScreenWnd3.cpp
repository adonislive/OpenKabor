// 0x0056e2b0 CSidlScreenWnd_CSidlScreenWnd
// Constructor: base CXWnd ctor with rect=(0,0,0,0), then Init1(parent, str, -257, NULL)
// CXStr members at 0x108, 0x10C, 0x120 add EH state transitions
#include "Interlocked.h"





#include "CXStr.h"   // (placement): before the "t" pragma, so CXStr's out-of-line ~CXStr / copy ctor keep the binary's /Os forms (as 0x0056e680)
#pragma optimize("t", on)   // (placement): moved above the header so its inline array dtor's copy takes the binary's "t" form (0x005705e0, 40 B)
#include "CSidlScreenWnd.h"

// 0x0056e2b0 CSidlScreenWnd_CSidlScreenWnd
CSidlScreenWnd::CSidlScreenWnd(CXWnd* parent, CXStr str) : CXWnd(parent, 0, CXRect(0, 0, 0, 0)), Selector(1) {   // 0x0056e2b0; CXWnd 0x00570e20
    Init1(parent, str, 0xfffffeff, 0);   // 0x0056e510
}
