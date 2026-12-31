
// 0x005a2220 CEditWnd::~CEditWnd (Mac, MMOBUGS)
#include "CXStr.h"
// the class is the header's CEditWnd (vtable 0x005eb34c) on CEditBaseWnd, its members (and the page
// array type CPagedArray_2220) now in CEditWnd.h, included here before the pragma as the local definitions were (was the local
// stand-ins g_0x005a7460 { virtual ~g_0x005a7460(); } and g_0x005a2220, whose own vtable ??_7g_0x005a2220 the dtor stored)
#include "CEditWnd.h"
#pragma optimize("t", on)
// Link-steering item, NOT recovered source: an identical-code twin of ??_GCEditWnd
// (0x005a2200) under its own name, emitted here ahead of ~CEditWnd; kept alive by tools/link.py's STEERING_KEEP, so link 8447's
// identical-code fold can keep THIS copy (eqgame's place) instead of the ctor file's (which loads first).
struct tu_context_005a2220 {
    void* twin(unsigned int flags)   // = ??_GCEditWnd's body
    {
        ((CEditWnd*)this)->CEditWnd::~CEditWnd();
        if (flags & 1)
            ::operator delete(this);
        return this;
    }
};
#pragma inline_depth(0)
void tu_context_005a2220_1(tu_context_005a2220* p) { p->twin(1); }
#pragma inline_depth()
CEditWnd::~CEditWnd() {   // 0x005a2220
}
#pragma optimize("", on)
