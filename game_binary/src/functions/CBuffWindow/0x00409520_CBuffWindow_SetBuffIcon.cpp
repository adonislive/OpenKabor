#include "CBuffWindow.h"
#include "CButtonWnd.h"
// 0x00409520 CBuffWindow_SetBuffIcon
#include "CTextureAnimation.h"


void CBuffWindow::SetBuffIcon(CButtonWnd* wnd, int cellIdx, int buffType)   // 0x00409520
{
    if (wnd == 0) return;

    if (cellIdx > -1) {
        if (buffType == -1) {
            wnd->ButtonTemplate.Normal = 0;
        } else if (buffType != 0) {
            wnd->ButtonTemplate.Normal = BlueIconBackground;
        } else {
            wnd->ButtonTemplate.Normal = RedIconBackground;
        }
        wnd->ButtonTemplate.NormalDecal->SetCurCell(cellIdx); // 0x00596430
    } else {
        wnd->ButtonTemplate.Normal = 0;
        wnd->ButtonTemplate.NormalDecal->SetCurCell(-1); // 0x00596430
    }
}
