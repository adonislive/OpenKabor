#include "CEditWnd.h"
#include "CXStr.h"
#include "CEditBaseWnd.h"

// 0x005c4ae0 CIMEComposition::revertToBackupText() (MMOBUGS EQClasses.h:2352; our earlier name: updateEditWindowSelection): gives
// the edit window back the saved text (CEditWnd::SetWindowTextA 0x005a3d00, a virtual) and caret (CEditBaseWnd::SetSel 0x005a74f0, from
// CursorPos to the end)
// Source shape: EditWnd read from the member at each use, without a local.
#include "Interlocked.h"



#pragma optimize("t", on)
#include "CIMEComposition.h"
void CIMEComposition::revertToBackupText()   // 0x005c4ae0
{
    if (EditWnd) {
        EditWnd->SetWindowTextA(Text);
        EditWnd->SetSel(CursorPos, -1); // 0x005a74f0
    }
}
#pragma optimize("", on)
