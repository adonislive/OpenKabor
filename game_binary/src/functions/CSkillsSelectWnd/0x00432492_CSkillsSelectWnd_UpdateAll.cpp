#include "CSkillsSelectWnd.h"

// 0x00432492 CSkillsSelectWnd_UpdateAll

#include "CXStr.h"

#include "CListWnd.h"


void CSkillsSelectWnd::UpdateAll()   // 0x00432492
{
    SkillSelectorList->DeleteAll();
    for (int i = 0; i < NumSkills; i++) {
        SkillSelectorList->AddString("Testing", -1, 0, 0); // 0x005797a0; 0x005fe3e4
        UpdateSkill(i); // 0x004324e6
    }
}
