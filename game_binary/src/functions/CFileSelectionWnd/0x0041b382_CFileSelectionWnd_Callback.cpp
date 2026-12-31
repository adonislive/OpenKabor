
// 0x0041b382 CFileSelectionWnd_Callback
// MMOBUGS's list's name only (EQClasses.h:1899, void Callback(bool)); ours: HandleFileDialogResult. It sends the caller
// notification 0x20 with the result (its callers pass 1 or 0), then Deactivate 0x0041b342. Callers: Activate 0x0041b276,
// WndNotification 0x0041b578 (five calls), CDisplay::NewUIProcessEscape 0x004a7a7c.

// vtable offset 0x88 = index 34 (Deactivate)

// vtable offset 0x84 = index 33 (WndNotification)


#include "CFileSelectionWnd.h"
void CFileSelectionWnd::Callback(bool param1)   // 0x0041b382 (bool: MMOBUGS's list; ours was unsigned char)
{
    if (CallerWnd) {
        CallerWnd->WndNotification(this, 0x20, (void*)(unsigned int)param1);
    }
    Deactivate();
}
