#include "CBuffWindow.h"
#include <stdio.h>  // sprintf (the real C runtime header)
#include "CSidlManager.h"
// 0x00408d3a CBuffWindow::CBuffWindow
// Twin: CGroupWnd 0x0041eebf, CContainerWnd 0x00416ae1, CFeedbackWnd 0x0041acaf (0x0056e1e0 CSidlScreenWnd::CSidlScreenWnd (4-arg) ctor pattern)
// Plus loop that allocates CTextureAnimation per buff slot

extern "C" int strings_ASpellIcons;  // "A_SpellIcons"; 0x005fb6f4


#include "CXStr.h"

#include "CTextureAnimation.h"


#include "CSidlScreenWnd.h"
#include "CButtonWnd.h"
#include "CControlTemplate.h"


// 0x00408d3a CBuffWindow::CBuffWindow
CBuffWindow::CBuffWindow(int* parent)
    : CSidlScreenWnd((CXWnd*)parent, CXStr("BuffWindow"), -1, 0)   // 0x005fc114
{
    Activated = 0;
    if (SidlPiece) {
        WindowStyleFlags |= ((CControlTemplate*)SidlPiece)->Style | 0x800;
        CreateChildren();
        BlueIconBackground = (CTextureAnimation*)(g_pSidlManager->FindAnimation(CXStr("BlueIconBackground")));   // 0x00809dbc; 0x005fc100
        RedIconBackground  = (CTextureAnimation*)(g_pSidlManager->FindAnimation(CXStr("RedIconBackground")));   // 0x00809dbc; 0x005fc0ec
        CTextureAnimation* found = (CTextureAnimation*)(g_pSidlManager->FindAnimation(CXStr((const char*)&strings_ASpellIcons)));   // 0x00809dbc; 0x005fb6f4
        for (int i = 0; i < 15; i++) {
            char buf[0x80];
            sprintf(buf, "Buff%d", i);  // 0x005c5f6c; 0x005fc0e4
            Buff[i] = (CButtonWnd*)GetChildItem(CXStr(buf));
            if (Buff[i]) {
                CTextureAnimations[i] = new CTextureAnimation();
                *CTextureAnimations[i] = *found;
                Buff[i]->ButtonTemplate.NormalDecal = CTextureAnimations[i];
                Buff[i]->IsOpen = 0;
                Buff[i]->WindowStyleFlags |= 0x800;
                SetBuffIcon(Buff[i], -1, 0);   // 0x00409520
            } else {
                CTextureAnimations[i] = 0;
            }
        }
        Init();
    }
}
