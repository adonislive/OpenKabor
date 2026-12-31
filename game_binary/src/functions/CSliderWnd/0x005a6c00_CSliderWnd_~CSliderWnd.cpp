
// 0x005a6c00 CSliderWnd::~CSliderWnd (Mac, MMOBUGS EQClasses.h:4069): destroys its thumb button template (its CXStr name at +0xFC) and the CXWnd base
// (~CXWnd 0x005711e0)


#pragma optimize("t", on)

#include "CXStr.h"

#include "CXWnd.h"   // the real base: ~CXWnd 0x005711e0 (was a local struct CXWnd { virtual ~CXWnd(); })

#include "CSliderWnd.h"

// Link-steering item, NOT recovered source: an identical-code twin of ??_GCSliderWnd
// (0x005a6be0) under its own name, emitted here ahead of ~CSliderWnd; kept alive by tools/link.py's STEERING_KEEP, so link 8447's
// identical-code fold can keep THIS copy (eqgame's place) instead of the ctor file's (which loads first).
struct tu_context_005a6c00 {
    void* twin(unsigned int flags)   // = ??_GCSliderWnd's body
    {
        ((CSliderWnd*)this)->CSliderWnd::~CSliderWnd();
        if (flags & 1)
            ::operator delete(this);
        return this;
    }
};
#pragma inline_depth(0)
void tu_context_005a6c00_1(tu_context_005a6c00* p) { p->twin(1); }
#pragma inline_depth()
CSliderWnd::~CSliderWnd() {}   // 0x005a6c00
