#include "CStmlWnd.h"
#pragma optimize("t", on)
// 0x00589100 CStmlWnd::CanGoBackward (Mac, MMOBUGS CanGoBackward()): whether there is an earlier history entry (HistoryIndex > 0)
bool CStmlWnd::CanGoBackward()   // 0x00589100
{
    int v = HistoryIndex;
    return v > 0;
}
