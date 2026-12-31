#include "CEditWnd.h"
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
// 0x005a21e0 CEditWnd::OnMove (Mac, MMOBUGS): recomputes the scroll range (CalculateScrollRange 0x005a4230)
#include "CXRect.h"
// 0x005a21e0 (the real virtual, so the vtable slot reaches it)
int CEditWnd::OnMove(CXRect oldRect)   // 0x005a21e0
{
    CalculateScrollRange();   // 0x005a4230
    return 0;
}
// Link-steering item, NOT recovered source: eqgame has CEditWnd's vtable-slot-67
// stub ?ResetWnd@CEditWnd@@UAEHXZ (return 0) right after OnMove; 0x005a1ed0 emits it (inline, pick any). This twin has its body and
// is emitted here; the de-define step makes the stub's name a second name of this copy (alias) and drops 0x005a1ed0's.
struct tu_context_005a21e0 {
    int stub() { return 0; }   // = ?ResetWnd@CEditWnd@@UAEHXZ's body
};
#pragma inline_depth(0)
void tu_context_005a21e0_1(tu_context_005a21e0* p) { p->stub(); }   // Link-steering item, NOT recovered source
#pragma inline_depth()
