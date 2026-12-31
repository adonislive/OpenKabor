#include "CButtonWnd.h"
// k9: SCOPED escaped pair whose lifetime ENDS after the first call, so its 8 bytes are freed and
// the later PLAIN scalar negativeIconWidth can be packed onto -0x28.
// ASSUMPTION BROKEN: "an escaped object's slot can never be recycled onto a later plain scalar"
// (a8/h7 measured 0x68, but there the escape kept the object live to the end of the function;
//  b1 scoped it but had NO CALL inside the scope, so D3 could not fire).

struct CBuffWnd_move {   // definer's declaration (0x00409733_CBuffWindow_MoveBuffWindowPosition.cpp: ?MoveBuffWindowPosition@CBuffWindow@@QAEXUCXPoint@@@Z)
};



#include "CBuffWindow.h"
#include "CXWnd.h"
struct CXRect_raw {   // a rect filled in place or field by field (not zero-built)
    int left, top, right, bottom;
    operator CXRect&() { return *(CXRect*)this; }
};
// Left on purpose (measured):
// - The five GetClientRect / GetInnerRect calls (vtable slots 54 / 53, +0xD8 / +0xD4) pass this function's own buffers
//   (rectBuffer, tempRectBuffer) as the hidden result pointer, as eqgame does, so the member-pointer calls read the slot.
//   Written `&GetClientRect()`, `&Buff[0]->GetClientRect()`, `GetInnerRect()`, `&(*currentIconPtr)->GetClientRect()` the
//   instructions are the same but the results share one compiler temporary at the bottom of the frame (frame 0x64 -> 0x5c).
// - The two icon walks keep currentIconPtr (a pointer stepped through Buff) because, written as Buff[iconIndex], c2 builds
//   the same pointer but sets it up after the first iconIndex >= 0xf test instead of before it (587 -> 601 B).
void CBuffWindow::RefreshIconArrangement()   // 0x004090e9
{
    int rectBuffer[2];
    CXRect_raw iconRect;
    CXRect_raw windowRect;
    CXRect_raw tempRectBuffer;
    int iconIndex;
    int rightEdge;
    int negativeIconWidth;

    iconIndex = 0;
    rightEdge = 0;
    iconRect.bottom = 0;
    iconRect.right = 0;
    iconRect.top = 0;
    iconRect.left = 0;
    {
        int negPair[2];
        negPair[0] = 0;
        negPair[1] = 0;

        if ((CXWnd*)Buff[0] == 0) {
            return;
        }

        CXRect* r = (this->*(*(CXRect* (CXWnd::**)(CXRect*) const)(*(char**)this + 0xd8)))((CXRect*)rectBuffer);   // slot 54
        windowRect.left = r->left + (int)((char*)negPair - (char*)negPair);
        windowRect.top = r->top;
        windowRect.right = r->right;
        windowRect.bottom = r->bottom;
    }

    CXRect* ir = (((CXWnd*)Buff[0])->*(*(CXRect* (CXWnd::**)(CXRect*) const)(*(char**)Buff[0] + 0xd8)))((CXRect*)rectBuffer);   // slot 54
    iconRect.left = ir->left;
    iconRect.top = ir->top;
    iconRect.right = ir->right;
    iconRect.bottom = ir->bottom;
    int iconWidth = (iconRect.right - iconRect.left) + 1;
    int iconHeight = (iconRect.bottom - iconRect.top) + 1;
    int columnCount = (windowRect.right - windowRect.left) / iconWidth;
    int rowCount = (windowRect.bottom - windowRect.top) / iconHeight;
    iconIndex = 0;

    if (InitFlag != 0) {
        (this->*(*(CXRect* (CXWnd::**)(CXRect*) const)(*(char**)this + 0xd4)))((CXRect*)rectBuffer);   // slot 53 (the result unused)
        if (columnCount <= 0) goto show_all;
        negativeIconWidth = -iconWidth;
        int columnsLeft = columnCount;
        int xPosition = windowRect.right - iconWidth;
        do {
            rightEdge = xPosition - windowRect.left;
            int columnIndex = 0;
            if (rowCount > 0) {
                int yAccum = 0;
                CButtonWnd** currentIconPtr = &Buff[iconIndex];   // left on purpose: the reason is above the function
                do {
                    if (iconIndex >= 0xf) break;
                    if (*currentIconPtr != 0) {
                        CXRect* p = (((CXWnd*)*currentIconPtr)->*(*(CXRect* (CXWnd::**)(CXRect*) const)(*(char**)*currentIconPtr + 0xd8)))((CXRect*)&tempRectBuffer);   // slot 54
                        iconRect.left = p->left;
                        iconRect.top = p->top;
                        iconRect.right = p->right;
                        iconRect.bottom = p->bottom;
                        (((CBuffWnd_move*)&iconRect)->*(void (CBuffWnd_move::*)(int, int))&CBuffWindow::MoveBuffWindowPosition)(rightEdge, yAccum);   // 0x00409733 (definer takes a by-value CXPoint; the caller's two ints kept)
                        ((CXWnd*)((*currentIconPtr)))->MoveAndInvalidate(iconRect); // 0x00573600
                        iconIndex++;
                        currentIconPtr++;
                    }
                    columnIndex++;
                    yAccum += iconHeight;
                } while (columnIndex < rowCount);
            }
            xPosition += negativeIconWidth;
        } while (--columnsLeft != 0);
    } else {
        if (rowCount <= 0) goto show_all;
        int yPos = 0;
        int rowsLeft = rowCount;
        do {
            int columnIndex = 0;
            if (columnCount > 0) {
                int xAccum = 0;
                CButtonWnd** currentIconPtr = &Buff[iconIndex];   // left on purpose: the reason is above the function
                do {
                    if (iconIndex >= 0xf) break;
                    if (*currentIconPtr != 0) {
                        CXRect* p = (((CXWnd*)*currentIconPtr)->*(*(CXRect* (CXWnd::**)(CXRect*) const)(*(char**)*currentIconPtr + 0xd8)))((CXRect*)&tempRectBuffer);   // slot 54
                        iconRect.left = p->left;
                        iconRect.top = p->top;
                        iconRect.right = p->right;
                        iconRect.bottom = p->bottom;
                        (((CBuffWnd_move*)&iconRect)->*(void (CBuffWnd_move::*)(int, int))&CBuffWindow::MoveBuffWindowPosition)(xAccum, yPos);   // 0x00409733 (definer takes a by-value CXPoint; the caller's two ints kept)
                        ((CXWnd*)((*currentIconPtr)))->MoveAndInvalidate(iconRect); // 0x00573600
                        iconIndex++;
                        currentIconPtr++;
                    }
                    columnIndex++;
                    xAccum += iconWidth;
                } while (columnIndex < columnCount);
            }
            yPos += iconHeight;
        } while (--rowsLeft != 0);
    }

    if (iconIndex >= 0xf) {
        return;
    }
show_all:
    {
        for (; iconIndex < 0xf; iconIndex++) {
            if (Buff[iconIndex] != 0) {
                Buff[iconIndex]->Show(0, 0); // 0x00572310
            }
        }
    }
}
