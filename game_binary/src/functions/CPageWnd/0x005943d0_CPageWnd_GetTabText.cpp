#include "CPageWnd.h"

#pragma optimize("t", on)
// 0x005943d0 CPageWnd::GetTabText (MMOBUGS CXStr GetTabText() const): a copy of the page's TabText; DrawTab 0x00593f80 calls it
CXStr CPageWnd::GetTabText() const   // 0x005943d0 (the page's TabText by value)
{
    return TabText;
}
#pragma optimize("", on)
