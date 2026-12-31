
// 0x005c1ec0 CGaugeWnd::~CGaugeWnd (Mac, MMOBUGS EQClasses.h:1959): destroys the three CXStr members (+0x120, +0x12c, +0x134), then
// the CXWnd part (~CXWnd 0x005711e0); vtable 0x005ebc20


#include "CXStr.h"

#include "CXWnd.h"   // the real base: ~CXWnd 0x005711e0

// Left on purpose: a local CGaugeWnd (only the dtor overridden). Tried with CGaugeWnd.h: this dtor's code stays identical,
// but the object then no longer defines its CXWnd::Draw copy (the real vtable names CGaugeWnd::Draw) and the image shifts
// 0x20 from 0x401024 (with the ~CXStr 0x00402247 copy dedefined and the old fold rows dropped, 0 of 4).
struct CGaugeWnd : CXWnd {
    char pad_120[0x120 - sizeof(CXWnd)];
    CXStr GaugeText;       // +0x120
    char pad_124_12c[8];
    CXStr PrevGaugeText;   // +0x12C
    char pad_130_134[4];
    CXStr GaugeTemplate;   // +0x134 (its Name, the only part the dtor frees)
    virtual ~CGaugeWnd();
};

#pragma optimize("t", on)
// 0x005c1ec0
CGaugeWnd::~CGaugeWnd()
{
}
#pragma optimize("", on)
