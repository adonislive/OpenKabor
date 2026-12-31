#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)

// 0x0056e0b0 CXWnd::Deactivate
// Empty function: just `ret` byte (c3) followed by NOP padding to 16-byte boundary

#include "CXWnd.h"
// 0x0056e0b0
inline void CXWnd::Deactivate()   // CXWnd vtable 0x005eaa94 slot 34 (was the C++ stand-in g_0x0056e0b0()) -- inline here (V-D):
{                                 // eqgame's copy is pick-any (COMDAT selection 2), so it never folds with the ordinary IndexAll
    return;
}
#pragma inline_depth(0)
void tu_context_0056e0b0(CXWnd* w) { w->CXWnd::Deactivate(); }   // V-D: emits the inline body out of line (REF drops the helper)
#pragma inline_depth()
