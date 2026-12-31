#include "CLoadskinWnd.h"
#include "CListWnd.h"
#include "CButtonWnd.h"
// 0x00425e1d CLoadskinWnd_CLoadskinWnd
// Twin: CGroupWnd, CFeedbackWnd, CSkillsSelectWnd, CSkillsWnd, CPlayerWnd



#include "CXStr.h"



#include "CSidlScreenWnd.h"
#include "CControlTemplate.h"


// 0x00425e1d
CLoadskinWnd::CLoadskinWnd(int* parent)
    : CSidlScreenWnd((CXWnd*)parent, CXStr("LoadskinWnd"), -1, 0)   // 0x005fd4a4
{
    SkinList = 0;
    LoadButton = 0;
    INIButton = 0;

    if (SidlPiece) {
        WindowStyleFlags |= ((CControlTemplate*)SidlPiece)->Style | 0x800;
        CreateChildren();
        Activated = 0;
        LoadButton = (CButtonWnd*)GetChildItem(CXStr("LoadButton"));   // 0x005fd498
        INIButton = (CButtonWnd*)GetChildItem(CXStr("INIButton"));   // 0x005fd48c
        if (LoadButton) {
            LoadButton->IsEnabled = 0;
        }
        if (INIButton) {
            INIButton->SetCheck(1); // 0x00595790
        }
        SkinList = (CListWnd*)GetChildItem(CXStr("SkinList"));   // 0x005fd480
        if (SkinList) {
            SkinList->SetColors(-1, 0xffffff00, 0xff808080); // 0x0057c7b0
            SkinList->SetColumnJustification(0, 0); // 0x005792d0
            SkinList->WindowStyleFlags &= ~0x200000;
        }
    }
}
