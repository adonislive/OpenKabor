#include "CXWndManager.h"
#include "CConfirmationDialog.h"
// 0x00415a80 CConfirmationDialog_Activate(int, unsigned int, char const*)
// __thiscall this=ESI RET 12, EBP frame, empty-dtor CXStr -> MOV [EBP+8],ESP

#include "CDisplay.h"


#include "CXStr.h"

#include "CXWnd.h"
#include "CStmlWnd.h"





#pragma optimize("y", off)
void CConfirmationDialog::Activate(int dialogType, unsigned int timeoutMs, char* messageText)   // 0x00415a80
{
    if (Activated)
        ExpireCurrentDialog();   // 0x00415b8e
    FocusWnd = g_pCXWndManager->GetFocusWnd(); // 0x00809db4; 0x005a07c0
    Category = dialogType;
    if ((int)YesButton != 0 && (int)NoButton != 0 && (int)Button != 0) {
        if (dialogType == 0x1d) {
            ((CXWnd*)(((CXWnd*)(int)YesButton)))->Show(0, 1); // 0x00572310
            ((CXWnd*)(((CXWnd*)(int)NoButton)))->Show(0, 1); // 0x00572310
            ((CXWnd*)(((CXWnd*)(int)Button)))->Show(1, 1); // 0x00572310
        } else {
            ((CXWnd*)(((CXWnd*)(int)YesButton)))->Show(1, 1); // 0x00572310
            ((CXWnd*)(((CXWnd*)(int)NoButton)))->Show(1, 1); // 0x00572310
            ((CXWnd*)(((CXWnd*)(int)Button)))->Show(0, 1); // 0x00572310
        }
    }
    if (timeoutMs < 1)
        Timeout = timeoutMs;
    else
        Timeout = g_pDisplay->GameTimeMs + timeoutMs;
    if (TextOutput != 0)
        TextOutput->SetSTMLTextWithoutHistory(CXStr(messageText)); // 0x00589010
    Center(); // 0x00574a80
    Show(1, 1); // 0x00572310
    Activated = 1;
}
#pragma optimize("y", on)
