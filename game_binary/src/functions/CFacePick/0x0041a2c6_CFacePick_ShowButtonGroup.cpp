// 0x0041a2c6 CFacePick_ShowButtonGroup (the face / hair / eyes / beard / wode rows)
// MMOBUGS's list's name only (EQClasses.h:1876, void ShowButtonGroup(int, bool)); Mac and PPC have no such name. Ours:
// ShowFacialFeatureUI. It shows or hides row n's down and up buttons (CXWnd::Show 0x00572310) and sets its text piece's
// AutoDraw. Caller: Init 0x0041a1bf (12 calls).
#include "CFacePick.h"
#include "CStaticScreenPieceTemplate.h"
void CFacePick::ShowButtonGroup(int featureIndex, bool isVisible)   // 0x0041a2c6 (bool: MMOBUGS's list; ours was int)
{
    if (featureIndex >= 0 && featureIndex < 7) {
        CXWnd *wnd1 = DownButton[featureIndex];
        if (wnd1)
            wnd1->Show(isVisible, 1); // 0x00572310
        CXWnd *wnd2 = UpButton[featureIndex];
        if (wnd2)
            wnd2->Show(isVisible, 1); // 0x00572310
        CStaticScreenPieceTemplate* piece = FeatureText[featureIndex];   // the row's text piece
        if (piece)
            piece->AutoDraw = isVisible;
    }
}
