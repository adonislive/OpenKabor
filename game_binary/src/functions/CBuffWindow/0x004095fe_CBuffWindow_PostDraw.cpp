#include "CXPoint.h"
#include "CXWnd.h"
// 0x004095fe CBuffWindow_PostDraw





#pragma optimize("y", off)
#include "CBuffWindow.h"
#include "CButtonWnd.h"
#include "CXWndManager.h"
struct CXRect_raw {   // a rect filled in place or field by field (not zero-built)
    int left, top, right, bottom;
    operator CXRect&() { return *(CXRect*)this; }
};
int CBuffWindow::PostDraw()   // 0x004095fe
{
    int counterA;
    int counterB;
    int counterC;
    int accumulator;
    CXRect_raw r1;
    CXRect_raw rect1;
    CXRect* pr;
    CXRect* p1;
    CXRect* p2;
    int r1left;
    int rtop;
    int rright;
    int r2bottom;
    int colSpan;
    int rowSpan;
    unsigned int flags;

    flags = (unsigned int)g_pCXWndManager->GetKeyboardFlags(); // 0x00809db4; 0x0059e6f0
    if ((((char)(flags >> 2)) & 1) != 0 && IsMouseOver != 0) {
        CXPoint pt;   // zero-built
        if (Buff[0] != 0) {
            int numCols;
            int numRows;
            int step;
            // Left on purpose (measured): the three GetClientRect calls (vtable slot 54, +0xD8) below pass this function's
            // own rects (rect1, rect2, r) as the hidden result pointer, as eqgame does, so the member-pointer calls read the slot.
            // Written `p1 = &GetClientRect(); p2 = &Buff[0]->GetClientRect(); pr = &Buff[counterA]->GetClientRect();` the results land in
            // compiler temporaries instead (309 -> 301 B).
            p1 = (this->*(*(CXRect* (CXWnd::**)(CXRect*) const)(*(char**)this + 0xd8)))((CXRect*)&rect1);   // slot 54
            r1left = p1->left;
            r1.top = p1->top;
            r1.right = p1->right;
            r1.bottom = p1->bottom;
            {
                CXRect_raw rect2;
                p2 = (((CXWnd*)Buff[0])->*(*(CXRect* (CXWnd::**)(CXRect*) const)(*(char**)Buff[0] + 0xd8)))((CXRect*)&rect2);   // slot 54
                colSpan = p2->top;
                r2bottom = p2->left;
                rowSpan = p2->bottom;
                rect1.top = colSpan;
                colSpan = p2->right - r2bottom;
                rowSpan = rowSpan - rect1.top;
                colSpan++;
                rowSpan++;
                numCols = (r1.right - r1left) / colSpan;
                numRows = (r1.bottom - r1.top) / rowSpan;
                step = colSpan / numCols;
            }
            counterA = 0;
            counterB = 0;
            if (numCols > 0) {
                accumulator = 0 + (int)((char*)&pt - (char*)&pt)
                                + (int)((char*)&numCols - (char*)&numCols)
                                + (int)((char*)&accumulator - (char*)&accumulator);
                do {
                    counterC = 0;
                    if (counterC < numRows) {
                        for (; counterC < numRows; counterC++) {
                            if (counterA >= 15) break;
                            if (Buff[counterA] != 0) {
                                CXRect_raw r;
                                pr = (((CXWnd*)Buff[counterA])->*(*(CXRect* (CXWnd::**)(CXRect*) const)(*(char**)Buff[counterA] + 0xd8)))((CXRect*)&r);   // slot 54
                                rtop = pr->top;
                                rright = pr->right;
                                accumulator++;
                                accumulator--;
                                pt.x = (rright - accumulator) - 5;
                                ((CXWnd*)Buff[counterA])->DrawTooltipAtPoint(CXPoint(pt.x, rtop + (counterB % 3) * 15)); // 0x00574800
                                counterA++;
                            }
                        }
                    }
                    counterB++;
                    accumulator += step;
                } while (counterB < numCols);
            }
        }
    }
    return 0;
}
#pragma optimize("", on)
