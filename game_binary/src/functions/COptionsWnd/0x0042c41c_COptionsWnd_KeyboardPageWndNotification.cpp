#include "COptionsWnd.h"
#include "CComboWnd.h"
#include "CButtonWnd.h"
#include "CConfirmationDialog.h"
// 0x0042c41c COptionsWnd_KeyboardPageWndNotification
class CConfirmationDialog;
#include "CXStr.h"
#include "CXWnd.h"
#include "CListWnd.h"

#include "StringTable.h"

#pragma optimize("y", off)
int COptionsWnd::KeyboardPageWndNotification(CXWnd* wnd, unsigned int notif, void* data)   // 0x0042c41c
{
    if (notif == 1) {
        if (wnd == KeyboardFilterCombobox) {
            UpdateKeyboardAssignmentList(); // 0x0042b07b
        }
        else if (wnd == KeyboardAssignmentList) {
            if (KeyAssignmentRow != -1 && KeyAssignmentColumn != -1) {
                KeyboardPageCancelKeypressAssignment(); // 0x0042c6a3
            }
            KeyAssignmentRow = (int)data;
            int col = KeyboardAssignmentList->GetCurCol(); // 0x00578e60
            KeyAssignmentColumn = col;
            if (col > 0) {
                char* str = g_pStringTable->getString(STR_PRESS_A_KEY, 0); // 0x007f9490; 0x00550efe
                KeyboardAssignmentList->SetItemText(KeyAssignmentRow, KeyAssignmentColumn, str); // 0x00579dc0
                ((CXWnd*)(this))->SetFocus(); // 0x00572290
            }
        }
        else if (wnd == DefaultKeysButton && g_pConfirmationDialog) {   // 0x0063d5d4
            char* msg = g_pStringTable->getString(STR_ARE_YOU_SURE_YOU_WANT_TO, 0); // 0x007f9490; 0x00550efe
            g_pConfirmationDialog->Activate(0x1c, 20000, msg); // 0x0063d5d4; 0x00415a80
        }
    }
    return 0;
}
#pragma optimize("", on)
