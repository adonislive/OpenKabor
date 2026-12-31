#include "CSkillsSelectWnd.h"
#include "CListWnd.h"
// 0x004324e6 CSkillsSelectWnd_UpdateSkill
#include "Interlocked.h"

#include "CXStr.h"

#include "StringTable.h"

#include "CEverQuest.h"


#include "SkillManager.h"


#pragma optimize("y", off)
void CSkillsSelectWnd::UpdateSkill(int idx)   // 0x004324e6
{
    if (idx >= 0 && idx < NumSkills) {
        int skillId = SkillIds[idx];
        if (skillId != -1) {
            CXStr text;
            if (skillId < 100) {
                text = g_pStringTable->getString(SkillDict[skillId]->nName, 0); // 0x007f9490; 0x00550efe ; 0x00576190
            } else {
                text = g_pEverQuest->GetInnateDesc(skillId - 100); // 0x00530118 ; 0x00576190
            }
            SkillSelectorList->SetItemText(idx, 0, *(CXStr*)&(text)); // 0x00579dc0
            SkillSelectorList->SetItemData(idx, skillId); // 0x00579d70
        }
    }
}
#pragma optimize("y", on)
