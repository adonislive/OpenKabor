#include "CTextureFont.h"
// 0x0057c650 CListWnd::HandleRButtonDown (Mac, MMOBUGS HandleRButtonDown(CXPoint, unsigned int); slot 17): on the enabled line
// under the point, makes the cell's column current, selects the row (SetCurSel 0x00579af0), scrolls it into view and tells the
// parent (WndNotification, slot 33, CXWnd's 0x00575470; message 3, the row); 0, -1 if the parent fails

#include "CListWnd.h"
#pragma optimize("t", on)







// 0x0057c650
int CListWnd::HandleRButtonDown(int x, int y, unsigned int flags)
{
    int i;
    int j;
    int result = -1;

    GetClientRect();   // the result unused

    if ((int)WindowStyleFlags & 0x200000) {
        FontPointer->GetHeight();
    }

    i = 0;
    if (i < Lines.count) {
        do {
            if (IsLineEnabled(i)) {
                CXRect rect = this->GetItemRect(i, -1);   // 0x0057bb40
                if (x >= rect.left && x < rect.right && y >= rect.top && y < rect.bottom) {
                    j = 0;
                    if (j < Columns.count) {
                        do {
                            CXRect* p = &this->GetItemRect(i, j);   // 0x0057bb40
                            rect.left = p->left;
                            rect.top = p->top;
                            rect.right = p->right;
                            rect.bottom = p->bottom;
                            if (x >= rect.left && x < rect.right && y >= rect.top && y < rect.bottom) {
                                CurCol = j;
                                break;
                            }
                            j++;
                        } while (j < Columns.count);
                    }
                    SetCurSel(i);
                    EnsureVisible(i);
                    if (ParentWnd != 0) {
                        if (ParentWnd->WndNotification(this, 3, (void*)i) < 0)
                            goto end;
                    }
                    goto skip;
                }
            }
            i++;
        } while (i < Lines.count);
    }
skip:
    result = 0;
end:
    return result;
}
#pragma optimize("", on)
