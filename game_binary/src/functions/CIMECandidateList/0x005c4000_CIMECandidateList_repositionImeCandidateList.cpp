// 0x005c4000 CIMECandidateList::repositionImeCandidateList (MMOBUGS EQClasses.h:2325, there with two arguments; one here): sizes the
// list window for the given number of items (CListWnd::GetItemHeight 0x0057b6d0 times n, plus 10) and places it 0xc8 wide at the
// caret (CIMEComposition::getCursorPoint 0x005c4450; 10 left of it, 10 below), kept inside the screen (CXWndManager's ScreenWidth / ScreenHeight; above the caret when
// it would leave the bottom) (CXWnd::MoveAndInvalidate 0x00573600); returns 1 without a composition or list window, else 0
#include "CXWnd.h"
#include "CXPoint.h"
#include "CIMEComposition.h"
#pragma optimize("t", on)

#include "CListWnd.h"


// Left on purpose (measured): the window's top and bottom as two ints build 0 of 4
struct TB_r { int top, bottom; };


#include "CXWndManager.h"

#include "CIMECandidateList.h"
int CIMECandidateList::repositionImeCandidateList(int itemCount) const   // 0x005c4000
{
    if (Composition == 0 || ListWnd == 0)
        return 1;

    CXPoint pt = Composition->getCursorPoint();   // 0x005c4450

    TB_r v;
    v.top = pt.y + 10;
    int left = pt.x - 10;
    int h = ListWnd->GetItemHeight(0) * itemCount + 10; // 0x0057b6d0
    v.bottom = h + v.top;
    int right = left + 0xc8;
    int maxX = g_pCXWndManager->ScreenWidth;   // 0x00809db4
    if (left < 0) {
        int adj = -left;
        left += adj;
        right += adj;
    } else if (right > maxX) {
        int adj = maxX - right;
        left += adj;
        right += adj;
    }

    if (v.bottom > g_pCXWndManager->ScreenHeight) {   // 0x00809db4
        v.top -= 10;
        v.bottom -= 10;
        h = -h;
        v.top += h;
        v.bottom += h;
    }

    ListWnd->MoveAndInvalidate(CXRect(left, v.top, right, v.bottom)); // 0x00573600
    return 0;
}
#pragma optimize("", on)
