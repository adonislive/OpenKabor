#include "CSkillsSelectWnd.h"
#include "CListWnd.h"
// 0x0043230f CSkillsSelectWnd_CSkillsSelectWnd
// Test: temp local p = field_350 for 2 writes, then field_350-> for last


#include "CXStr.h"


#include "CSidlScreenWnd.h"


// 0x0043230f CSkillsSelectWnd::CSkillsSelectWnd
CSkillsSelectWnd::CSkillsSelectWnd(int* parent)
    : CSidlScreenWnd((CXWnd*)parent, CXStr("SkillsSelectWindow"))
{
    OwnerWnd = 0;
    NumSkills = 0;
    TypesToDisplay = 0;
    if (SidlPiece) {
        CreateChildren();
        Activated = 0;
        CListWnd* lw = (CListWnd*)GetChildItem(CXStr("SKSW_SkillSelectorList"));
        SkillSelectorList = lw;
        lw->SetColors(-1, 0xffffff00, 0xff808080); // 0x0057c7b0
        CListWnd* p = SkillSelectorList;
        p->FixedHeight = 1;
        p->LineHeight = 0x10;
        SkillSelectorList->WindowStyleFlags &= ~0x200000;
    }
}
