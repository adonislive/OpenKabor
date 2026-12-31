#include "CSkillsWnd.h"
extern "C" void LogUIError(const char*);   // 0x00435eae

#include "CXStr.h"


#include "CSidlScreenWnd.h"
#include "CListWnd.h"


// 0x0043273a CSkillsWnd::CSkillsWnd
CSkillsWnd::CSkillsWnd(int* parent)
    : CSidlScreenWnd((CXWnd*)parent, CXStr("SkillsWindow"))
{
    if (SidlPiece) {
        CreateChildren();
        Activated = 0;
        SkillList = (CListWnd*)GetChildItem(CXStr("SkillList"));
        if (!SkillList) {
            LogUIError("SkillsWindow error: could not find child 'SkillList'");  // 0x00435eae; P2.4c-3: original text
 // LogUIError
        } else {
            SkillList->SetColors(-1, 0xffffff00, 0xff808080);
            SkillList->SetColumnJustification(0, 0);
            SkillList->SetColumnJustification(1, 1);
            SkillList->SetColumnJustification(2, 1);
            CListWnd* skillList = SkillList;
            skillList->FixedHeight = 1;
            skillList->LineHeight = 0x10;
            SkillList->HeaderTextColor = 0xff8aa3ff;
        }
        DoneButton = (CXWnd*)GetChildItem(CXStr("DoneButton"));
        SkillCount = 0;
    }
}
