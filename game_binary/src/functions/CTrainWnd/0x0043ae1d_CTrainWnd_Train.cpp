#include "CTrainWnd.h"
#include "Packets.h"   // the message records this file sends
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQPlayer.h"
#include "EQ_PC.h"
// 0x0043ae1d CTrainWnd_Train (this=ESI)
// Recipe from twin CSkillsWnd_UpdateSkill (build_token_string 11-arg cdecl,
// getString thiscall, SkillDict = ((int**)&g_0x007f7aec)[id], CharInfo layout)

extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays); World (pass &World)
#include "SkillManager.h"

#include "EQ_Character.h"
#include "CListWnd.h"


#include "CEverQuest.h"


#include "StringTable.h"




extern "C" int  BitchCanTrain(EQ_PC* charInfo, int m170, int isLang, int idx);       // 0x004efc95; BitchCanTrain (cdecl)
class EQ_PC;
int __cdecl CostToTrain(EQ_PC* character, int isTrainer, float costMultiplier, int skillIndex);   // 0x004ef6c7
extern "C" void HandleMoney(EQ_PC* charInfo, long cost);                           // 0x004f2e27; HandleMoney (cdecl)
extern "C" void send_message(int world, int op, char* data, int sz, int reliable); // 0x0054e51a; send (cdecl)


#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
void CTrainWnd::Train()   // 0x0043ae1d
{
    char buf[1024];
    trainMsg msg;   // message 0x4140: train this skill (or language)
    int newSkillFlag = 0;

    if ((int)SkillList == 0) return;
    int curSel = ((CListWnd*)(((CListWnd*)(int)SkillList)))->GetCurSel(); // 0x00578e40
    if (curSel == -1) return;

    int skillId = Skills[curSel].SkillId;
    short index;
    int isLang;

    if (skillId > 99) {
        if (BitchCanTrain(g_pCharInfo, Skills[curSel].TrainerLevel, 1, skillId - 100) == 0) return;   // 0x004efc95
        index = (short)(skillId - 100);
        isLang = 1;
    } else {
        if (BitchCanTrain(g_pCharInfo, Skills[curSel].TrainerLevel, 0, skillId) == 0) return;   // 0x004efc95
        index = (short)skillId;
        isLang = 0;
        newSkillFlag = ((short)g_pCharInfo->HasSkill(skillId) == 0); // 0x004b9f08
    }
    int skillIndex = (int)index;
    int cost = CostToTrain(g_pCharInfo, isLang, CostValue, skillIndex);

    if (cost > g_pCharInfo->Copper +
        (g_pCharInfo->Silver +
        (g_pCharInfo->Gold +
         g_pCharInfo->Platinum * 10) * 10) * 10) {
        build_token_string_PARAM(buf, (int)(STR_TELLS_YOU_YOU_CANNOT_AFFORD_THE_TRAINING), (char*)(g_pEverQuest->trimName(g_pGMSpawn->Name)), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x00537d39 */;
        g_pEverQuest->dsp_chat(buf, 0x111, 1); // 0x00537f99
        return;
    }

    if (cost != 0) HandleMoney(g_pCharInfo, cost);   // 0x004f2e27

    msg.gMasterId = (short)g_pGMSpawn->SpawnId;
    msg.language = isLang;
    msg.skill = skillIndex;
    send_message((int)&g_world, OP_GMTrainSkill, (char*)&msg, sizeof(msg), 1);   // 0x0054e51a

    if (newSkillFlag != 0) {
        g_pCharInfo->Skills[skillIndex] =
            SkillDict[skillIndex]->MinLevel[g_pCharInfo->Class];
        g_pCharInfo->PracticePoints--;
        build_token_string_PARAM(buf, (int)(STR_TELLS_YOU_YOU_HAVE_LEARNED_THE), (char*)(g_pEverQuest->trimName(g_pGMSpawn->Name)), (char*)(g_pStringTable->getString(SkillDict[skillIndex]->nName, 0)), 0, 0, 0, 0, 0, 0, 0) /* 0x00537d39 */ /* 0x00550efe */;   // 0x007f9490
        g_pEverQuest->dsp_chat(buf, 0x111, 1); // 0x00537f99
    } else {
        if (skillId > 99) {
            if (g_pCharInfo->Languages[skillId - 100] == 0) {
                build_token_string_PARAM(buf, (int)(STR_TELLS_YOU_YOU_HAVE_LEARNED_THE), (char*)(g_pEverQuest->trimName(g_pGMSpawn->Name)), (char*)(g_pEverQuest->GetLangDesc(skillId - 100)), 0, 0, 0, 0, 0, 0, 0) /* 0x00537d39 */ /* 0x0052d997 */;
            } else {
                build_token_string_PARAM(buf, (int)(STR_TELLS_YOU_YOU_HAVE_INCREASED_YOUR_FLUENCY), (char*)(g_pEverQuest->trimName(g_pGMSpawn->Name)), (char*)(g_pEverQuest->GetLangDesc(skillId - 100)), 0, 0, 0, 0, 0, 0, 0) /* 0x00537d39 */ /* 0x0052d997 */;
            }
            g_pEverQuest->dsp_chat(buf, 0x111, 1); // 0x00537f99
            g_pCharInfo->PracticePoints--;
            g_pCharInfo->Languages[skillId - 100]++;
            goto done;
        }
        g_pCharInfo->PracticePoints--;
        g_pCharInfo->Skills[skillId]++;
        build_token_string_PARAM(buf, (int)(STR_TELLS_YOU_YOU_HAVE_INCREASED_YOUR_SKILL), (char*)(g_pEverQuest->trimName(g_pGMSpawn->Name)), (char*)(g_pStringTable->getString(SkillDict[skillId]->nName, 0)), 0, 0, 0, 0, 0, 0, 0) /* 0x00537d39 */ /* 0x00550efe */;   // 0x007f9490
        g_pEverQuest->dsp_chat(buf, 0x111, 1); // 0x00537f99
    }
done:
    UpdateSkill(curSel); // 0x0043a9e5
}
