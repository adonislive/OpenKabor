#include "EQPlayer.h"
#include "CTrainWnd.h"
// 0x0043a33e CTrainWnd_WndNotification

#include "SkillManager.h"


#include "CListWnd.h"



#include "CEverQuest.h"


#include "StringTable.h"



#include "CSidlScreenWnd.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
int CTrainWnd::WndNotification(CXWnd* sender, unsigned int msg, void* data)   // 0x0043a33e
{
    char message[1024];

    if ((*(unsigned int*)&msg) == 1) {
        if ((int)sender == (int)DoneButton) {
            Deactivate();
            return 1;
        }
        if ((int)sender == (int)TrainButton) {
            Train(); // 0x0043ae1d
        } else {
            if ((int)sender != (int)SkillList) goto base;
            int sel = SkillList->GetCurSel(); // 0x00578e40
            if (sel != -1 && g_pGMSpawn != 0) {
                int skillId = Skills[sel].SkillId;
                if (skillId > 99) {
                    build_token_string_PARAM((char*)(message), (int)(STR_SAYS_INTERESTED_IN_TRAINING_IN_THE), (char*)(g_pEverQuest->trimName(g_pGMSpawn->Name)), (char*)g_pEverQuest->GetLangDesc(skillId - 100), 0, 0, 0, 0, 0, 0, 0) /* 0x00537d39 */ /* 0x0052d997 */;
                } else {
                    build_token_string_PARAM((char*)(message), (int)(STR_SAYS_INTERESTED_IN_TRAINING_IN), (char*)(g_pEverQuest->trimName(g_pGMSpawn->Name)), (char*)(g_pStringTable->getString(SkillDict[skillId]->nName, 0)), 0, 0, 0, 0, 0, 0, 0) /* 0x00537d39 */ /* 0x00550efe */;   // 0x007f9490
                }
                g_pEverQuest->dsp_chat(message, 0xf, 1); // 0x00537f99
            }
        }
        UpdateRight(); // 0x0043a4a0
        return 1;
    }

    if ((*(unsigned int*)&msg) == 0xe) {
        int* p;
        if (*(volatile unsigned int*)&data == 0) {
            SortByName = 1;
            p = &SortNameParam;
        } else {
            if (*(volatile unsigned int*)&data != 1 && *(volatile unsigned int*)&data != 2) goto base;
            SortByName = 0;
            p = &SortValueParam;
        }
        *p = -*p;
        UpdateAll(true); // 0x0043a738
    }

base:
    return ((CSidlScreenWnd*)(this))->CSidlScreenWnd::WndNotification(sender, (*(unsigned int*)&msg), (void*)((*(unsigned int*)&data))); // 0x0056e920
}
