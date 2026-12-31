#include "CFileSelectionWnd.h"
// 0x0041ba6a CFileSelectionWnd_UpdateButtons
// MMOBUGS's list's name only (EQClasses.h:1912, void UpdateButtons(void)); ours: updateFileDialogButtonStates. It enables OK
// unless the entry box reads "My Computer", and Up while there is folder history. Callers: Activate 0x0041b276,
// WndNotification 0x0041b578 (five calls).
// __thiscall, this=EDI, SEH __EH_prolog, 2 CXStr locals
// Twin pattern: CFileSelectionWnd member access on m_entry (0x140), m_upButton (0x148),
//               m_okButton (0x14C), m_historyCount (0x7CC) — matches the solved constructor 0x0041af9a.


#include "CXStr.h"
#include "CEditWnd.h"
#include "CButtonWnd.h"



void CFileSelectionWnd::UpdateButtons()   // 0x0041ba6a
{
    if (OK != 0) {
        bool hasValid = true;
        if (Entry != 0) {
            CXStr str1("My Computer");   // 0x005fcf2c
            hasValid = (Entry->GetWindowTextA().Compare(str1, 0) != 0);   // slot 69
        }
        OK->IsEnabled = hasValid;
    }
    if (UpButton != 0) {
        UpButton->IsEnabled = (HistoryCount > 0);
    }
}
