#define LINK_STEERING_CLabel   // link-steering item, NOT recovered source: see CLabel.h and the steering ctor below


// 0x005a8300 CLabel::~CLabel (Mac, MMOBUGS)
#include "CLabel.h"
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)

// 0x005a8300
// Link-steering item, NOT recovered source: an unreferenced ctor overload before the real function, so VC6
// emits the vtable and ??_G / ??_E right after it, ahead of the real function, as eqgame has them; /OPT:REF drops it.
CLabel::CLabel(int) : CXWnd(0, 0, CXRect()) {}

CLabel::~CLabel()   // 0x005a8300, compiler stores vtable 0x005eb870, then calls ~CXWnd 0x005711e0
{
}
