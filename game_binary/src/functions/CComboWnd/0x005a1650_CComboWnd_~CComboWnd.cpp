// 0x005a1650 CComboWnd::~CComboWnd (Mac, MMOBUGS)
// destroys the +0x108 button template, then the CXWnd base (~CXWnd 0x005711e0)
#pragma optimize("t", on)
#include "CXStr.h"
#include "CComboWnd.h"   // on the header class (was the stand-in g_0x005a1650_t : a local CXWnd)
// Link-steering item, NOT recovered source: an identical-code twin of ??_GCComboWnd
// (0x005a1630) under its own name, emitted here ahead of ~CComboWnd. The ctor file emits ??_GCComboWnd too and loads first, so
// it keeps that name; with this twin kept alive, link 8447's identical-code fold can keep THIS copy (the eqgame place) instead.
struct tu_context_005a1650 {
    void* twin(unsigned int flags)   // = ??_GCComboWnd's body
    {
        ((CComboWnd*)this)->CComboWnd::~CComboWnd();
        if (flags & 1)
            ::operator delete(this);
        return this;
    }
};
#pragma inline_depth(0)
void tu_context_005a1650_1(tu_context_005a1650* p) { p->twin(1); }
#pragma inline_depth()
// 0x005a1650
CComboWnd::~CComboWnd() {   // the compiler stores the vtable (0x005eb250), destroys Unknown108, calls ~CXWnd 0x005711e0
}
