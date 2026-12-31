#include "CFileSelectionWnd.h"
// 0x0041b342 CFileSelectionWnd_Deactivate
#include "CXWnd.h"
#include "CXWndManager.h"
void CFileSelectionWnd::Deactivate()   // 0x0041b342
{
    Activated &= 0;
    if ((void*)g_pCXWndManager->GetFocusWnd() == (void*)(int)Entry) {   // 0x00809db4; 0x005a07c0
        if ((int)CallerWnd)
            ((CXWnd*)(((CXWnd*)(int)CallerWnd)))->SetFocus(); // 0x00572290
    }
    Show(0, 1); // 0x00572310
    ClearFileList();   // 0x0041c077
}
