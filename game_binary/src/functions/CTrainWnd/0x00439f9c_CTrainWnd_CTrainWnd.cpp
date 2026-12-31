#include "CXWnd.h"
#include "CTrainWnd.h"
#include "CListWnd.h"
// 0x00439f9c CTrainWnd_CTrainWnd
// __thiscall, RET 4 (1 stack param = parent), returns this in EAX

extern "C" int  sprintf(char*, const char*, ...);


#include "CXStr.h"

#include "CSidlScreenWnd.h"
#include "CControlTemplate.h"



// 0x00439f9c CTrainWnd::CTrainWnd
CTrainWnd::CTrainWnd(int* parent)
    : CSidlScreenWnd((CXWnd*)parent, CXStr("TrainWindow"))   // 0x005fe980
{
    if (SidlPiece) {
        WindowStyleFlags |= ((CControlTemplate*)SidlPiece)->Style | 0x800;
        CreateChildren();
        Activated = 0;

        TrainButton = (CXWnd*)GetChildItem(CXStr("TrainButton"));   // 0x005fb308
        if ((int*)TrainButton) {
            TrainButton->IsEnabled = 0;
        }

        DoneButton = (CXWnd*)GetChildItem(CXStr((const char*)"DoneButton"));  // 0x005fb2f0
        SkillList = (CListWnd*)GetChildItem(CXStr((const char*)"SkillList"));   // 0x005fe480

        if (SkillList) {
            SkillList->SetColors(-1, 0xffffff00, 0xff808080); // 0x0057c7b0
            SkillList->SetColumnJustification(0, 0); // 0x005792d0
            SkillList->SetColumnJustification(1, 1); // 0x005792d0
            SkillList->SetColumnJustification(2, 1); // 0x005792d0
            SkillList->SetColumnJustification(3, 1); // 0x005792d0
            SkillList->SetColumnJustification(4, 1); // 0x005792d0
            SkillList->SetColumnJustification(5, 1); // 0x005792d0
            SkillList->SetColumnJustification(6, 1); // 0x005792d0
            CListWnd* p = SkillList;
            p->FixedHeight = 1;
            p->LineHeight = 0x18;
            SkillList->HeaderTextColor = 0xff8aa3ff;
        }

        for (int i = 0; i < 4; i++) {
            char buf[256];
            sprintf(buf, "CoinCount%d", i);   // 0x005fe974
            CoinCount[i] = (CXWnd*)GetChildItem(CXStr(buf));
        }

        ExpLabel = (CXWnd*)GetChildItem(CXStr("ExpLabel"));   // 0x005fe968
        PracticeLabel = (CXWnd*)GetChildItem(CXStr("PracticeLabel"));   // 0x005fe958
        PracticeCount = (CXWnd*)GetChildItem(CXStr("PracticeCount"));   // 0x005fe948
        MoneyLabel = (CXWnd*)GetChildItem(CXStr("MoneyLabel"));   // 0x005fe93c
        SetZLayer(0x14);

        SortValueParam = -1;
        SortNameParam = 1;
        SortByName = 1;
    }
}
