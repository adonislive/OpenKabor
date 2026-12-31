#include "CTrainWnd.h"

// 0x0043a738 CTrainWnd_UpdateAll


#include "CXStr.h"

#include "CListWnd.h"


void CTrainWnd::UpdateAll(bool resort)   // 0x0043a738 (bool: Mac, PPC, MMOBUGS's list; was char)
{
    SkillList->SetCurSel(-1); // 0x00579af0

    if (resort) {
        if (SortByName) {
            SortNames(SortNameParam); // 0x0043a877
        } else {
            SortSkillsByValue(SortValueParam); // 0x0043a929
        }
    }

    if (SkillList) {
        SkillList->DeleteAll();
        for (int i = 0; i < NumSkills; i++) {
            SkillList->AddString("testing", -1, 0, 0); // 0x005797a0; 0x005fba64
            UpdateSkill(i); // 0x0043a9e5
        }
    }

    UpdateRight(); // 0x0043a4a0
}
