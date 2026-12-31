#include "CSkillsSelectWnd.h"
#include "EQ_PC.h"
// 0x004325c0 CSkillsSelectWnd_SetTypesToDisplay
// count/idx declared BEFORE the memset loop, dict AFTER -> count=EBX, dict=EDI (correct).

#include "SkillManager.h"



void CSkillsSelectWnd::SetTypesToDisplay(int typeMask)   // 0x004325c0
{
    if ((typeMask & 3) != 0) {
        int count = 0;

        int k = 0;
        for (int n = 0x84; n != 0; n--) {
            SkillIds[k] = -1;
            k++;
        }

        int idx = 0;
        SkillManager** dict = SkillDict;   // SkillDict is the global skill table (g_0x007f7aec), not this window's
        do {
            SkillManager* e;
            char show = 0;
            if ((typeMask & 1) != 0) {
                if ((typeMask & 1) != 0 &&
                    (g_pCharInfo->HasSkill(idx) == 0 || // 0x004b9f08
                     (e = *dict)->Unknown09 == 0 ||
                     e->AltTimer != 0))
                    show = 0;
                else
                    show = 1;
            }
            if ((typeMask & 2) != 0) {
                if (show ||
                    (g_pCharInfo->HasSkill(idx) != 0 && // 0x004b9f08
                     (e = *dict)->Unknown09 != 0 &&
                     e->AltTimer != 0))
                    show = 1;
            }
            if (show) {
                SkillIds[count++] = idx;
            }
            idx++;
            dict++;
        } while ((int)dict < (int)(SkillDict + 100));

        if (g_pCharInfo->Innates[11] != (short)0xff) {
            SkillIds[count++] = 0x6f;
        }
        if (g_pCharInfo->Innates[7] != (short)0xff) {
            SkillIds[count++] = 0x6b;
        }
        if (g_pCharInfo->Innates[5] != (short)0xff) {
            SkillIds[count++] = 0x69;
        }
        NumSkills = count;
        UpdateAll(); // 0x00432492
        TypesToDisplay = typeMask;
    }
}
