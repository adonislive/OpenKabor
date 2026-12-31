// 0x0057c8a0 CListWnd::OnMove (Mac, MMOBUGS OnMove(CXRect); slot 36): recalculates the line heights (0x0057b880) and the scroll
// range (0x0057b8f0), keeps the current row in view (0x0057ba60) and moves the cell edit box onto its cell, clipped to the client
// rect (MoveAndInvalidate 0x00573600); 0. OnResize 0x0057c9d0 is the same code.

#include "CListWnd.h"
#include "CEditWnd.h"




#pragma optimize("t", on)

#include "CXWnd.h"
// 0x0057c8a0
int CListWnd::OnMove(CXRect oldRect)
{
    CalculateLineHeights();   // 0x0057b880
    CalculateVSBRange();
    EnsureVisible(GetCurSel());
    if (EditWnd != 0) {
        CXRect out = GetClientRect();
        out.left++;
        int oLeft = out.left;
        unsigned int idx = EditWnd->XMLIndex;
        CXRect oc;
        oc.top = out.top;
        oc.right = out.right;
        oc.bottom = out.bottom;
        CXRect* pr = &this->GetItemRect(idx / (unsigned int)Columns.count, idx % (unsigned int)Columns.count);   // GetItemRect's hidden result pointer used as its return value on purpose: eqgame reads the rect through the returned pointer (measured: the by-value result changes the code)

        CXRect result;
        result.left = -1; result.top = -1; result.right = -1; result.bottom = -1;
        if (pr->right >= oLeft && pr->left <= oc.right &&
            pr->top <= oc.bottom && pr->bottom >= oc.top) {
            result.left   = (pr->left   > oLeft)     ? pr->left   : oLeft;
            result.top    = (pr->top    > oc.top)    ? pr->top    : oc.top;
            result.right  = (pr->right  < oc.right)  ? pr->right  : oc.right;
            result.bottom = (pr->bottom < oc.bottom) ? pr->bottom : oc.bottom;
        }
        EditWnd->MoveAndInvalidate(*(CXRect*)&(result)); // 0x00573600
    }
    return 0;
}

#pragma optimize("", on)
