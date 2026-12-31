// 0x0056e1e0 CSidlScreenWnd::CSidlScreenWnd
// Constructor overload: like 0x0056e2b0 but takes 4 args (parent, str, p3, p4)
// CXStr members at 0x108, 0x10C, 0x120 add EH state transitions
#include "Interlocked.h"





#include "CXStr.h"   // (placement): before the "t" pragma, so CXStr's out-of-line ~CXStr / copy ctor keep the binary's /Os forms (as 0x0056e680)
#pragma optimize("t", on)   // (placement): moved above the header so its inline array dtor's copy takes the binary's "t" form (0x005705e0, 40 B)
#include "CSidlScreenWnd.h"

// 0x0056e1e0 CSidlScreenWnd::CSidlScreenWnd
CSidlScreenWnd::CSidlScreenWnd(CXWnd* parent, CXStr str, int p3, char* p4) : CXWnd(parent, 0, CXRect(0, 0, 0, 0)), Selector(1) {   // 0x0056e1e0; CXWnd 0x00570e20
    Init1(parent, str, p3, p4);   // 0x0056e510
}
