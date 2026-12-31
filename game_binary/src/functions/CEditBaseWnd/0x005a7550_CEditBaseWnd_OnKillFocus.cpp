#pragma optimize("t", on)
#include "CEditBaseWnd.h"
// 0x005a7550 CEditBaseWnd::OnKillFocus (MMOBUGS EQClasses.h:1571; vtable +0xa8): collapses the selection to its end; 0
int CEditBaseWnd::OnKillFocus(CXWnd* next) {   // 0x005a7550
    Caret_Start = Caret_End;
    return 0;
}
