// 0x0059fb10 CXWndManager::IsWindowPieceDown (Mac, MMOBUGS EQClasses.h:5078 bool IsWindowPieceDown(const CXWnd*, int) const): 1 when the window
// is the active one, the mouse is still on it over that piece, and the mode is the one that piece's press started (a scroll button,
// or a box in mode 0x15)
#include "CXWnd.h"

#include "CXWndManager.h"

#pragma optimize("t", on)
bool CXWndManager::IsWindowPieceDown(const CXWnd* pWnd, int piece) const   // 0x0059fb10
{
    if (pWnd == ActiveWnd) {
        int outPiece = 0x1d;
        if (FindWnd(AbsMouse, &outPiece) == pWnd) {   // 0x005a0530 (definer takes CXPoint by value, const)
            if (CursorMode == 10 && piece == 7)  return outPiece == 7;
            if (CursorMode == 13 && piece == 8)  return outPiece == 8;
            if (CursorMode == 11 && piece == 10) return outPiece == 10;
            if (CursorMode == 12 && piece == 11) return outPiece == 11;
            if (CursorMode == 15 && piece == 12) return outPiece == 12;
            if (CursorMode == 16 && piece == 13) return outPiece == 13;
            if (CursorMode == 18 && piece == 15) return outPiece == 15;
            if (CursorMode == 19 && piece == 16) return outPiece == 16;
            if (CursorMode == 21 && outPiece == PressedPiece && piece == outPiece) return 1;
        }
    }
    return 0;
}
#pragma optimize("", on)
