// 0x0056f4f0 CSidlScreenWnd_CreateChildren
// (on the real classes -- was the views PieceTpl_cc / PieceList_cc / PieceElem_cc and the stand-in stub_0057ded0)
#pragma optimize("t", on)

#include "CSidlScreenWnd.h"
#include "CSidlManager.h"
#include "CScreenTemplate.h"   // the screen's (or page's) template: its pieces at +0x6C

void CSidlScreenWnd::CreateChildren()   // 0x0056f4f0
{
    if (SidlPiece) {
        for (int i = 0; i < ((CScreenTemplate*)SidlPiece)->Pieces.count; i++) {   // a CScreenTemplate or a CPageTemplate (Pieces at +0x6C in both)
            CScreenPieceTemplate* elem = ((CScreenTemplate*)SidlPiece)->Pieces[i];
            if (elem->IsType(0x14)) {   // 0x0057ded0: a control
                CXWnd* child = g_pSidlManager->CreateXWndFromTemplate(this, (CControlTemplate*)elem);   // 0x00809dbc; 0x0059bc40
                if (child) {
                    child->OnResize(-1, -1);   // slot 37
                    if (!FirstVScrollChild && (child->WindowStyleFlags & 1)) {
                        FirstVScrollChild = child;
                    }
                }
            }
        }
        OnResize(-1, -1);
    }
}
