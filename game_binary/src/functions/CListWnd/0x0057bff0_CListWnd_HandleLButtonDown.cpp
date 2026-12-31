#include "CEditWnd.h"
#include "CXPoint.h"
#include "CXWnd.h"
#include "CEditBaseWnd.h"
#include "CTextureFont.h"
// 0x0057bff0 CListWnd::HandleLButtonDown (Mac, MMOBUGS HandleLButtonDown(CXPoint, unsigned int); slot 13; was ours,
// HandleListItemClick). A click in the client rect over a hovered separator starts dragging it and makes the list the window
// manager's ActiveWnd; in the header it goes to OnHeaderClick 0x0057be40; on an enabled line it finds the cell, then on an
// editable column (flag 1) opens the cell edit box over it (CEditWnd 0x005a1ed0), else selects (style 0x20000: modifier bits 1
// and 2 together clear the selection, bit 1 extends it, bit 2 toggles the row, neither selects the row alone; otherwise SetCurSel
// 0x00579af0); it scrolls the row into view, keeps it as PressedLine (not while the cursor carries a click-stick item) and tells
// the parent (WndNotification, slot 33, CXWnd's 0x00575470: message 1, then 4 with bit 0x10). A click outside closes the edit box
// (0x0057c530) and, for a popup list (style 0x100000) that is the ActiveWnd, releases it, hides the list and tells the parent
// (message 10). 0, -1 if the parent fails.
#include "CListWnd.h"

#pragma optimize("t", on)

struct TRB { int t, r, b; };

#include "CXStr.h"


#include "CXWndManager.h"
extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr: the address of the window manager pointer





extern "C" void g_ctx_pad_CListWnd_HandleLButtonDown(void) { }   // 0x0057bff0; the same original pad, named per file (as 0x00579dc0's g_ctx_pad_sit): one shared name _g_ctx_pad would be defined in 32 objects (a link duplicate)

// 0x0057bff0
int CListWnd::HandleLButtonDown(int x, int y, unsigned int modifierKeys)
{
    int result = -1;
    int py = (*(CXPoint*)&x).y;
    int top, hl, hl2;
    CXRect* pr;
    {
    CXRect rect = GetClientRect();
    pr = &rect;
    hl = (rect.left ? rect.left : rect.left);
    ++hl;
    hl2 = (hl ? hl : hl);
    if ((*(CXPoint*)&x).x >= hl2) {
    if ((*(CXPoint*)&x).x < rect.right) {
    if (py >= rect.top) {
    int hb = (rect.bottom ? rect.bottom : rect.bottom);
    if (py < hb)
    {
        if (HoverSeparator != -1 && DraggingSeparator == -1) {
            DraggingSeparator = HoverSeparator;
            CXWndManager* mgr = *g_ppCXWndManager;   // 0x00809c34
            if (mgr->ActiveWnd != this) {
                mgr->ActiveWndCount = 1;
                mgr->ActiveWnd = this;
                goto zero;
            }
            int c44 = mgr->ActiveWndCount;
            mgr->ActiveWnd = this;
            mgr->ActiveWndCount = c44 + 1;
            goto zero;
        }

        top = (rect.top ? rect.top : rect.top);
        goto inside;
    }
    }
    }
    }
    goto oob;
    }
inside:
    {
        if (WindowStyleFlags & 0x200000) {
            CXRect hdr;
            *(TRB*)&hdr.top = *(TRB*)&pr->top;
            CTextureFont* font = FontPointer;
            int h = font->GetHeight();
            hdr.bottom = top + h + 4;
            if ((*(CXPoint*)&x).x >= hl && (*(CXPoint*)&x).x < hdr.right && py >= hdr.top && py < hdr.bottom) {
                return OnHeaderClick(*(CXPoint*)&x);
            }
            FontPointer->GetHeight();
        }

        int row = 0;
        if (Lines.count <= 0) { goto zero; }
        for (;;) {
            if (IsLineEnabled(row)) {
                CXRect itemRect = this->GetItemRect(row, -1);   // 0x0057bb40
                if ((*(CXPoint*)&x).x >= itemRect.left && (*(CXPoint*)&x).x < itemRect.right && (*(CXPoint*)&x).y >= itemRect.top && (*(CXPoint*)&x).y < itemRect.bottom) {

                int col = 0;
                if (0 < Columns.count) {
                    do {
                        CXRect* p = &this->GetItemRect(row, col);   // 0x0057bb40
                        itemRect.left = p->left;
                        itemRect.top = p->top;
                        itemRect.right = p->right;
                        itemRect.bottom = p->bottom;
                        if ((*(CXPoint*)&x).x >= itemRect.left && (*(CXPoint*)&x).x < itemRect.right && (*(CXPoint*)&x).y >= itemRect.top && (*(CXPoint*)&x).y < itemRect.bottom) {
                            CurCol = col;
                            break;
                        }
                        col++;
                    } while (col < Columns.count);
                }

                if (EditWnd != 0) {
                    int cur = EditWnd->XMLIndex;
                    int idx2 = Columns.count * row + col;
                    if (cur != idx2) {
                        CloseAndUpdateEditWindow();
                    }
                }

                if (GetColumnFlags(col) & 1) {
                    SetCurSel(row);
                    if (EditWnd == 0) {
                        int idx;
                        CEditWnd* e = new CEditWnd((CXWnd*)this, (unsigned int)idx, *(CXRect*)&itemRect, (idx = Columns.count * row + col, 0));   // 0x005a1ed0
                        EditWnd = e;
                        e->WindowStyleFlags |= 0x80000;
                    } else {
                        EditWnd->XMLIndex = Columns.count * row + col;
                        EditWnd->MoveAndInvalidate(*(CXRect*)&(itemRect)); // 0x00573600
                    }
                    EditWnd->SetWindowTextA(GetItemText(row, col));
                    EditWnd->Show(1, 1); // 0x00572310
                    EditWnd->SetSel(0, -1); // 0x005a74f0
                    EditWnd->SetFocus(); // 0x00572290
                    CXWndManager* mgr = *g_ppCXWndManager;   // 0x00809c34
                    if (mgr->ActiveWnd != this) {
                        mgr->ActiveWndCount = 1;
                        mgr->ActiveWnd = this;
                    } else {
                        mgr->ActiveWnd = this;
                        mgr->ActiveWndCount = mgr->ActiveWndCount + 1;
                    }
                } else {
                    if (WindowStyleFlags & 0x20000) {
                        if ((modifierKeys & 1) && (modifierKeys & 2)) {
                            ClearAllSel();
                        } else if (modifierKeys & 1) {
                            ExtendSel(row);
                        } else if (modifierKeys & 2) {
                            ToggleSel(row);
                        } else {
                            ClearAllSel();
                            ToggleSel(row);
                        }
                    } else {
                        SetCurSel(row);
                    }
                }

                EnsureVisible(row);
                if ((*g_ppCXWndManager)->CursorMode != 0x17 || (*g_ppCXWndManager)->ClickStickInfo.StickData == 0) {   // 0x00809c34
                    PressedLine = row;
                }
                if (ParentWnd == 0) { goto zero; }
                if (ParentWnd->WndNotification(this, 1, (void*)row) < 0) goto end;
                if ((modifierKeys & 0x10) == 0) { goto zero; }
                if (ParentWnd->WndNotification(this, 4, (void*)row) < 0) goto end;
                goto zero;
                }
            }
            row++;
            if (row >= Lines.count) { goto zero; }
        }
    }
oob:
    {
        CloseAndUpdateEditWindow();
        if ((WindowStyleFlags & 0x100000) == 0) { goto zero; }
        CXWndManager* mgr = *g_ppCXWndManager;   // 0x00809c34
        if (mgr->ActiveWnd != this) { goto zero; }
        mgr->ActiveWndCount = mgr->ActiveWndCount - 1;
        if (mgr->ActiveWndCount <= 0) mgr->ActiveWnd = 0;
        Show(0, 1);
        if (ParentWnd == 0) { goto zero; }
        if (ParentWnd->WndNotification(this, 10, 0) < 0) goto end;
    }
zero:
    result = 0;
end:
    return result;
}
