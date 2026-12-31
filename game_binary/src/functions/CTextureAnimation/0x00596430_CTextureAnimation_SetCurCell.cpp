// 0x00596430 CTextureAnimation::SetCurCell
#pragma optimize("t", on)

#include "CTextureAnimation.h"
void CTextureAnimation::SetCurCell(int cell)   // 0x00596430
{
    if (Grid == 0) return;
    if (cell < 0) {
        GridCell = -1;
        TexRect.left = 0;
        TexRect.top = 0;
        TexRect.right = 0;
        TexRect.bottom = 0;
        CurCell = 0;
        return;
    }
    if (GridCell == cell) return;

    STextureAnimationFrame& first = Cells[0];   // the grid texture: cell 0
    CXRect* rc = &first.Piece.Rect;
    int w = rc->right;
    int cw = rc->left;
    int h = rc->bottom;
    int cols = rc->top;   // one variable: first the texture's top, then the column count (measured: a separate top changes the code)
    w -= cw;
    h -= cols;
    cw = CellWidth;
    cols = w / cw;
    int rows = h / CellHeight;
    int perTexture = rows * cols;

    int index = 0;
    if (cell < Cells.count * perTexture) {
        GridCell = cell;
        CurCell = cell / perTexture;
        index = cell - (cell / perTexture) * perTexture;
    } else {
        GridCell = 0;
        CurCell = 0;
    }

    int outA, outB;
    if (Vertical) {
        outB = index / rows;
        outA = index - outB * rows;
    } else {
        outA = index / cols;
        outB = index - outA * cols;
    }

    TexRect.top = CellHeight * outA;
    TexRect.bottom = TexRect.top + CellHeight;
    TexRect.left = CellWidth * outB;
    TexRect.right = TexRect.left + cw;
}
#pragma optimize("", on)
