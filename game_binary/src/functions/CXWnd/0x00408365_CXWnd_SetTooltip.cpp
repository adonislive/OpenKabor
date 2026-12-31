#include "CXWnd.h"

// 0x00408365 CXWnd_SetTooltip
// SEH from CXStr destructor, copies text to tooltip field (offset 0x64)
#include "CXStr.h"
void CXWnd::SetTooltip(CXStr text) {
    ToolTipText = text;
}
