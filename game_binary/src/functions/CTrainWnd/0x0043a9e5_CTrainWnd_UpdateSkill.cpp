#include "EQ_PC.h"
extern int g_0x005fe8e0; // rankArray base
extern int g_0x005fe90c[]; // rankStrIds base (a table, was spelled as its first element -- TB)
extern int g_0x005fe938; // rankCount
extern int g_0x005fe98c; // string for cost<=0 cols
#include "CTrainWnd.h"
// 0x0043a9e5 CTrainWnd_UpdateSkill
// __thiscall, this=ESI, /Os, SEH (local CXStr dtor via __EH_prolog)
// Twin: CSkillsWnd::UpdateSkill (0x004329d6, solved) -- same algorithm; CTrainWnd uses
//       helper calls GetSkillOrLanguageName/Value instead of inlining the lookups.
// CXStr(const char*)->SetItemText loop idiom from CRaidWnd::ClearPlayerList (0x004307eb).
#include "Interlocked.h"

extern "C" int g_0x005fba28;     // string pushed for value==0xff
extern "C" int g_0x0062ffe0;     // EmptyStringValue
#include "SkillManager.h"
extern "C" int g_0x00806154;     // itoa numbuffer

#include <stdlib.h>  // _itoa (the real C runtime header)
class EQ_PC;
int __cdecl CostToTrain(EQ_PC* character, int isTrainer, float costMultiplier, int skillIndex);   // 0x004ef6c7

#include "CXStr.h"



#include "StringTable.h"
#include "CListWnd.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8






void CTrainWnd::UpdateSkill(int skillIndex)   // 0x0043a9e5
{
    CXStr str;
    if (!SkillList) {
        return;
    }

    int value;
    int skillId = Skills[skillIndex].SkillId;
        str = GetSkillOrLanguageName(skillId);   // 0x0043a7d2 (the class's own member)
        value = GetSkillOrLanguageValue(skillId); // 0x0043a805
        SkillList->SetItemText(skillIndex, 0, str); // 0x00579dc0

        int colorIndex = 0;
        int rankIdx = 0;
        int count = g_0x005fe938;
        if (count > 0) {
            int* p = &g_0x005fe8e0;
            while (rankIdx < count) {
                int sv_b = value;
                if (sv_b <= *p) {
                    colorIndex = rankIdx;
                    if (rankIdx == 9 && skillId > 99 && sv_b == 100) {
                        colorIndex = 10;
                    }
                    break;
                }
                rankIdx++;
                p++;
            }
        }

        char buf[1024];
        if (value == 0xfe) {
            build_token_string_PARAM((char*)(buf), (int)(STR_LEVEL_CAPS), (char*)(_itoa(SkillDict[skillId]->MinLevel[g_pCharInfo->Class],
                             (char*)&g_0x00806154, 10)), 0, 0, 0, 0, 0, 0, 0, 0);  // 0x005d65ab
            ((CXStr*)(&str))->PrintString(buf); // 0x00578110
        } else if (value == 0xff) {
            build_token_string_PARAM((char*)(buf), (int)(STR_LEVEL_CAPS), (char*)&g_0x005fba28, 0, 0, 0, 0, 0, 0, 0, 0);
            ((CXStr*)(&str))->PrintString(buf); // 0x00578110
        } else {
            char* s = g_pStringTable->getString(g_0x005fe90c[colorIndex], 0); // 0x007f9490; 0x00550efe
            str = (const char*)s;
        }
        SkillList->SetItemText(skillIndex, 1, str); // 0x00579dc0

        str = (const char*)&g_0x0062ffe0;
        if (value < 0xfe) {
            ((CXStr*)(&str))->PrintString((const char*)"%d", value); // 0x00578110; 0x005fb348
        }
        SkillList->SetItemText(skillIndex, 2, str); // 0x00579dc0

        int c;
        for (c = 3; c < 7; c++) {
            SkillList->SetItemText(skillIndex, c, (const char*)&g_0x0062ffe0); // 0x00579dc0
        }

        int cost = CostToTrain(g_pCharInfo, skillId > 0x63 ? 1 : 0, CostValue,
                                skillId > 0x63 ? skillId - 100 : skillId);
        Skills[skillIndex].Cost = cost;
        if (cost > 0) {
            rankIdx = 6;
            do {
                ((CXStr*)(&str))->PrintString((const char*)"%d", cost % 10); // 0x00578110; 0x005fb348
                SkillList->SetItemText(skillIndex, rankIdx, str); // 0x00579dc0
                cost = cost / 10;
                if (cost == 0) {
                    break;
                }
                rankIdx--;
            } while (rankIdx >= 4);
            ((CXStr*)(&str))->PrintString((const char*)"%d", cost); // 0x00578110; 0x005fb348
            SkillList->SetItemText(skillIndex, 3, str); // 0x00579dc0
        } else {
            for (c = 3; c < 7; c++) {
                SkillList->SetItemText(skillIndex, c, (const char*)&g_0x005fe98c); // 0x00579dc0
            }
        }
}
