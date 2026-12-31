#define LINK_STEERING_CSidlScreenWnd   // link-steering item, NOT recovered source: see CSidlScreenWnd.h and the steering ctor below
// 0x0056e0e0 CSidlScreenWnd::CSidlScreenWnd
// Constructor: base CXWnd ctor with rect param, then Init 0x0056e380
// CXStr members at 0x108, 0x10C, 0x120 add EH state transitions
#include "Interlocked.h"


#include "CXStr.h"   // (placement): before the "t" pragma, so CXStr's out-of-line ~CXStr / copy ctor keep the binary's /Os forms (as 0x0056e680)
#pragma optimize("t", on)   // (placement): moved above the header so its inline array dtor's copy takes the binary's "t" form (0x005705e0, 40 B)
#include "CSidlScreenWnd.h"




// Link-steering item, NOT recovered source: an unreferenced ctor overload before the real function, so VC6
// emits the vtable and ??_G / ??_E right after it, ahead of the real function, as eqgame has them; /OPT:REF drops it.
CSidlScreenWnd::CSidlScreenWnd(int) : CXWnd(0, 0, CXRect()) {}

// 0x0056e0e0 CSidlScreenWnd::CSidlScreenWnd
CSidlScreenWnd::CSidlScreenWnd(CXWnd* parent, unsigned int u, CXRect rect, CXStr str) : CXWnd(parent, u, rect), Unknown0FC(0), Selector(1) {   // 0x0056e0e0; CXWnd 0x00570e20
    Init(parent, u, rect, str, 0xfffffeff, 0);   // 0x0056e380
}
