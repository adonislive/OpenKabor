#include "CTrainWnd.h"

// 0x0043a929 CTrainWnd_SortSkillsByValue
// PPC (SortSkill__9CTrainWndFi) and MMOBUGS's list (EQClasses.cpp:2939) name it SortSkill; ours stays, since it says how
// it sorts (by skill value), which sets it apart from SortNames 0x0043a877.



void CTrainWnd::SortSkillsByValue(int sortDirection)   // 0x0043a929
{
    int i = 0;
    if (0 < NumSkills) {
        do {
            int currentValue = GetSkillOrLanguageValue(Skills[i].SkillId); // 0x0043a805
            int bestMatch = i;
            int j = i + 1;
            if (j < NumSkills) {
                int sortFlag = sortDirection > 0;
                do {
                    int newValue = GetSkillOrLanguageValue(Skills[j].SkillId); // 0x0043a805
                    int diff = newValue - currentValue;
                    if ((diff > 0) == sortFlag) {
                        currentValue = GetSkillOrLanguageValue(Skills[j].SkillId); // 0x0043a805
                        bestMatch = j;
                    }
                    j++;
                } while (j < NumSkills);
                if (i != bestMatch) {
                    SwapSkill(i, bestMatch); // 0x0043a829
                }
            }
            i++;
        } while (i < NumSkills);
    }
}
