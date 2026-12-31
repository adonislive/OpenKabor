#include "CGemsGameWnd.h"
#include "CSidlScreenWnd.h"
#include "CLabel.h"
#include "CXSize.h"
// 0x0041d57c CGemsGameWnd_PostDraw - member function

#pragma optimize("y", off)





int CGemsGameWnd::PostDraw()   // 0x0041d57c
{
    CXRect base;
    CXSize gemSize;
    int gemType;
    int row;
    int col;
    int st;
    int su;
    bool highlightFlag;
    bool isHighlighted;

    if (GameState == 1) {
        CXRect rect;   // zero-built
        CXRect* m1 = &GameView->GetClientRect();
        base.left = m1->left;
        base.top = m1->top;

        for (row = 0; row < 10; row++) {
            for (col = 0; col < 0xc; col++) {
                gemType = Board[col][row].BlockType;
                if (gemType >= 0) {
                    rect.left = CellWidth * row + 6 + base.left;
                    isHighlighted = false;
                    rect.top = CellHeight * col + Board[col][row].DropCount + 0x15 + base.top;
                    rect.right = GemWidth;
                    rect.bottom = GemHeight;
                    rect.right += rect.left;
                    rect.bottom += rect.top;
                    DrawSpellGem(gemType, *(CXRect*)&(rect), BadSpecial(gemType), isHighlighted); // 0x0041d469, 0x0041d9f2
                }
            }
        }

        st = ActiveSpecial;
        if (st == 0x1c) {
        } else {
            CXRect* m2 = &Next->GetClientRect();
            rect.left = m2->left;
            rect.top = m2->top;
            gemSize.cy = GemHeight;
            highlightFlag = false;
            base.left = rect.left - 3;
            base.top = rect.top + 0x14;
            gemSize.cx = GemWidth;
            rect.top = base.top;
            base.right = gemSize.cx + base.left;
            gemSize.cy = gemSize.cy + base.top;
            rect.left = base.left;
            rect.right = base.right;
            rect.bottom = gemSize.cy;
            DrawSpellGem(NextGem, *(CXRect*)&(rect), BadSpecial(NextGem), highlightFlag); // 0x0041d469, 0x0041d9f2
        }

        su = ActiveSpecial;
        if (su == -1) {
        } else {
            CXRect* m3 = &Special->GetClientRect();
            rect.left = m3->left;
            rect.top = m3->top;
            gemSize.cy = GemHeight;
            highlightFlag = false;
            base.left = rect.left + 7;
            base.top = rect.top + 0x14;
            gemSize.cx = GemWidth;
            rect.top = base.top;
            base.right = gemSize.cx + base.left;
            gemSize.cy = gemSize.cy + base.top;
            rect.left = base.left;
            rect.right = base.right;
            rect.bottom = gemSize.cy;
            DrawSpellGem(ActiveSpecial, *(CXRect*)&(rect), BadSpecial(ActiveSpecial), highlightFlag); // 0x0041d469, 0x0041d9f2
        }
    }

    return 0;
}

#pragma optimize("y", on)
