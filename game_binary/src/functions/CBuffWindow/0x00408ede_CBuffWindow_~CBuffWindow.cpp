#include "CBuffWindow.h"
#include "CButtonWnd.h"
#include "CTextureAnimation.h"
// 0x00408ede CBuffWindow_~CBuffWindow

typedef char CBuffWindow_base_size_check[sizeof(CSidlScreenWnd) == 0x134 ? 1 : -1];
// 0x00408ede
CBuffWindow::~CBuffWindow()   // 0x00408ede (0x0056e680)
{
    for (int i = 0; i < 15; i++) {
        CButtonWnd* button = Buff[i];
        if (button) {
            button->ButtonTemplate.NormalDecal = 0;
            delete CTextureAnimations[i];
        }
    }
}
