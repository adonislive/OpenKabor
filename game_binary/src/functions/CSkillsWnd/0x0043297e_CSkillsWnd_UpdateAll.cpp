#include "CSkillsWnd.h"

// 0x0043297e CSkillsWnd_UpdateAll

#include "CXStr.h"

#include "CListWnd.h"


void CSkillsWnd::UpdateAll()   // 0x0043297e
{
    if (SkillList) {
        SkillList->DeleteAll();
        for (int i = 0; i < SkillCount; i++) {
            SkillList->AddString("testing", -1, 0, 0); // 0x005797a0; 0x005fba64
            UpdateSkill(i); // 0x004329d6
        }
    }
}
