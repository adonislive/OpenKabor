#include "CSidlScreenWnd.h"

#include "CTargetWnd.h"

// STAND-IN for CXStr until CXStr's own turn (choice T1 (c)): this file's existing complete CXStr,
// now `class` to match the forward declaration in CXWnd.h.
#include "CXStr.h"
#include "CControlTemplate.h"

namespace UdpLibrary {   // definer's declaration (?ProcessIcmpErrors@UdpManager@UdpLibrary@@QAEXXZ, 0x0043777e: the folded empty member)
class UdpManager { public: void ProcessIcmpErrors(); };
}

// 0x0043770b CTargetWnd::CTargetWnd
// 4-parameter base ctor: (parent, CXStr("TargetWindow"), -1, 0)
// 0x0043770b
CTargetWnd::CTargetWnd(CXWnd* parent)   // 0x0043770b, base CSidlScreenWnd ctor 0x0056e1e0
    : CSidlScreenWnd(parent, CXStr("TargetWindow"), -1, 0)   // 0x005fe708
{
    if (SidlPiece) {
        WindowStyleFlags |= ((CControlTemplate*)SidlPiece)->Style | 0x800;
        ((CSidlScreenWnd*)(this))->CreateChildren(); // 0x0056f4f0
        Activated = 0;
        ((UdpLibrary::UdpManager*)this)->ProcessIcmpErrors();   /* 0x0043777e */
    }
}
