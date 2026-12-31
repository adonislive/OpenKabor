#include "CTrainWnd.h"

// 0x0043a877 CTrainWnd_SortNames


#include <string.h>  // strcmp (the real C runtime header)


void CTrainWnd::SortNames(int direction)   // 0x0043a877
{
    int i = 0;
    if (0 < NumSkills) {
        do {
            char* currentName = GetSkillOrLanguageName(Skills[i].SkillId); // 0x0043a7d2
            int bestMatch = i;
            int j = i + 1;
            if (j < NumSkills) {
                do {
                    if (strcmp(GetSkillOrLanguageName(Skills[j].SkillId), currentName) == direction) {  // 0x005c6940; 0x0043a7d2
                        currentName = GetSkillOrLanguageName(Skills[j].SkillId); // 0x0043a7d2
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
