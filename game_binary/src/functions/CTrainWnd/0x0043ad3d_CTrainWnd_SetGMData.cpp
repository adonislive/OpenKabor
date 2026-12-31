#include "CTrainWnd.h"
#include "EQ_PC.h"
// 0x0043ad3d CTrainWnd_SetGMData

extern "C" int __cdecl checkLang(EQ_PC*, int);  // 0x004ef555



void CTrainWnd::SetGMData(short* skillData, unsigned char* langData, float flagValue)   // 0x0043ad3d
{
    CostValue = flagValue;
    NumSkills = 0;
    int i = 0;
    do {
        if (i == 0x48) goto next_skill;
        if (skillData[i] > 252) goto next_skill;
        if (skillData[i] <= 0) goto next_skill;
        if ((g_pCharInfo->Skills)[i] == 0xff) goto next_skill;
        if (i == 0x21) goto next_skill;
        if (i == 0x0f) goto next_skill;

        Skills[NumSkills].SkillId = i;
        Skills[NumSkills].TrainerLevel = (int)skillData[i];
        NumSkills++;

    next_skill:
        i++;
    } while (i < 100);

    int j = 0;
    do {
        if (checkLang(g_pCharInfo, j)) {   // 0x004ef555
            if (langData[j] > 0) {
                Skills[NumSkills].SkillId = j + 100;
                Skills[NumSkills].TrainerLevel = 100;
                NumSkills++;
            }
        }
        j++;
    } while (j < 32);

    UpdateAll(false); // 0x0043a738
}
