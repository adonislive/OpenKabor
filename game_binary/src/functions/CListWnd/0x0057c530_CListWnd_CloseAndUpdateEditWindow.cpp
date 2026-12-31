// 0x0057c530 CListWnd::CloseAndUpdateEditWindow (Mac, MMOBUGS CloseAndUpdateEditWindow()): when the cell edit box is showing and
// the list is the window manager's ActiveWnd, releases it, hides the box (Show 0x00572310), sends the parent the box's cell (row,
// column) and text (GetDisplayString, slot 64, CEditWnd's 0x005a3890; WndNotification, slot 33, CXWnd's 0x00575470: message 0x10)
// and resets the box (0x005a21f0)
#include "CListWnd.h"
#include "CXWndManager.h"
extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr: the address of the window manager pointer

#include "CXStr.h"




struct Loc_cu { int cell[2]; CXStr editStr; };

#pragma optimize("t", on)
#include "CXWnd.h"
#include "CEditBaseWnd.h"
#include "CEditWnd.h"
// 0x0057c530
void CListWnd::CloseAndUpdateEditWindow()
{
    if (EditWnd != 0 && EditWnd->IsVisible != 0) {
        CXWndManager* mgr = *g_ppCXWndManager;   // 0x00809c34
        if (mgr->ActiveWnd == this) {
            int cnt = --mgr->ActiveWndCount;
            if (cnt <= 0)
                mgr->ActiveWnd = 0;

            EditWnd->Show(0, 1); // 0x00572310

            if (ParentWnd != 0) {
                Loc_cu L;
                L.cell[0] = EditWnd->XMLIndex / (unsigned int)Columns.count;
                L.cell[1] = EditWnd->XMLIndex % (unsigned int)Columns.count;
                L.editStr = EditWnd->GetDisplayString();   // slot 64, 0x005a3890
                ParentWnd->WndNotification(this, 0x10, L.cell);   // slot 33
            }
            EditWnd->ResetWnd();   // 0x005a21f0; slot 67
        }
    }
}
#pragma optimize("", on)
