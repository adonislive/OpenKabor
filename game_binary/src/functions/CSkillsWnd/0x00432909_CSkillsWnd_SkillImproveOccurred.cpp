#include "CSkillsWnd.h"

// 0x00432909 CSkillsWnd::SkillImproveOccurred
// thiscall, ECX=this, 1 stack arg (int skillId), RET 4


void CSkillsWnd::SkillImproveOccurred(int skillId)   // 0x00432909
{
    if (!Activated)
        return;
    for (int i = 0; i < SkillCount; i++) {
        if (SkillIds[i] == skillId) {
            UpdateSkill(i); // 0x004329d6
            return;
        }
    }
}
