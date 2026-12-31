#include "CXStr.h"   // first, before any optimize pragma: CXStr's out-of-line ~CXStr / copy ctor take the binary's /Os forms (CXStr checklist item 15)


// 0x00589010 CStmlWnd::SetSTMLTextWithoutHistory (Mac, MMOBUGS SetSTMLTextWithoutHistory(CXStr)): SetSTMLText 0x00588e50 with no
// history entry added (the current one updated) and no link record
#pragma optimize("t", on)
#include "CStmlWnd.h"
void CStmlWnd::SetSTMLTextWithoutHistory(CXStr text)   // 0x00589010
{
    SetSTMLText(text, 0, 0); // 0x00588e50
}
#pragma optimize("", on)
