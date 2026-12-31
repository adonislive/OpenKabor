#include "EQ_PC.h"
#include <stdlib.h>  // _itoa (the real C runtime header)
extern int g_0x005fe3ec; // skillRankArray[]
extern int g_0x005fe418[]; // skillRankStrIds[] (a table, was spelled as its first element -- TB)
extern int g_0x005fe444; // skillRankCount
extern int g_0x005fe49c; // "??" string
#include "CListWnd.h"
#include "CSkillsWnd.h"
// 0x004329d6 CSkillsWnd_UpdateSkill
#include "Interlocked.h"

extern "C" int g_0x0062ffe0;        // EmptyStringValue
#include "SkillManager.h"
extern "C" int g_0x00806154;        // numbuffer1 buffer
class CEverQuest;

#include "CXStr.h"
#include "EQ_Character.h"

#include "StringTable.h"

#include "CEverQuest.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8





void CSkillsWnd::UpdateSkill(int skillIdx)   // 0x004329d6
{
    if (SkillList) {
        CXStr str;
        int skillID = SkillIds[skillIdx];
        int skillValue;
        if (skillID < 100) {
            SkillManager* dictEntry = SkillDict[skillID];
            char* s = g_pStringTable->getString(dictEntry->nName, 0); // 0x007f9490; 0x00550efe
            str = s; // 0x00576190
            EQ_PC* ci = g_pCharInfo;
            int b = ci->Skills[skillID];
            skillValue = b;
            if (b == 0xff) {
                skillValue = (short)(ci)->HasSkill(skillID); // 0x004b9f08
            }
        } else {
            char* desc = g_pEverQuest->GetLangDesc(skillID - 100); // 0x0052d997
            str = desc; // 0x00576190
            skillValue = g_pCharInfo->Languages[skillID - 100];
        }
        SkillList->SetItemText(skillIdx, 0, *(CXStr*)&(str)); // 0x00579dc0

        int rankResult = 0;
        int rankIdx = 0;
        int sz = g_0x005fe444;
        if (sz > 0) {
            int* p = &g_0x005fe3ec;
            while (rankIdx < sz) {
                int sv_b = skillValue;
                if (sv_b <= *p) {
                    rankResult = rankIdx;
                    if (rankIdx == 9 && skillID > 99 && sv_b == 100) {
                        rankResult = 10;
                    }
                    break;
                }
                rankIdx++;
                p++;
            }
        }

        char buf[1024];
        if (skillValue == 0xfe) {
            build_token_string_PARAM((char*)(buf), (int)(STR_LEVEL_CAPS), (char*)(_itoa(SkillDict[skillID]->MinLevel[g_pCharInfo->Class], (char*)((int)&g_0x00806154), 10)), 0, 0, 0, 0, 0, 0, 0, 0);  // 0x005d65ab
            ((CXStr*)(&str))->PrintString(buf); // 0x00578110
        } else if (skillValue == 0xff) {
            build_token_string_PARAM((char*)(buf), (int)(STR_LEVEL_CAPS), (char*)&g_0x005fe49c, 0, 0, 0, 0, 0, 0, 0, 0);
            ((CXStr*)(&str))->PrintString(buf); // 0x00578110
        } else {
            char* s = g_pStringTable->getString(g_0x005fe418[rankResult], 0); // 0x007f9490; 0x00550efe
            str = s; // 0x00576190
        }

        SkillList->SetItemText(skillIdx, 1, *(CXStr*)&(str)); // 0x00579dc0
        str = (const char*)&g_0x0062ffe0; // 0x00576190
        if (skillValue < 0xfe) {
            ((CXStr*)(&str))->PrintString((const char*)"%d", skillValue); // 0x00578110; 0x005fb348
        }
        SkillList->SetItemText(skillIdx, 2, *(CXStr*)&(str)); // 0x00579dc0
    }
}
