#include "EQPlayer.h"
#include "Packets.h"   // the message records this file sends
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQ_PC.h"   // the real class
// 0x0047ea1f EQ_Main_doLearn  (member fn, ECX=this, this = ESI)

extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays); World (object; take address)
#include "SkillManager.h"

extern "C" int  BitchCanTrain(EQ_PC* charInfo, int skill, int isLang, int skillValue); // 0x004efc95; BitchCanTrain
class EQ_PC;
int __cdecl CostToTrain(EQ_PC* character, int isTrainer, float costMultiplier, int skillIndex);   // 0x004ef6c7
extern "C" void HandleMoney(EQ_PC* charInfo, long cost);                             // 0x004f2e27; HandleMoney
extern "C" void send_message(int world, int op, char* data, int sz, int reliable); // 0x0054e51a; send_message

#include "CEverQuest.h"
#include "EQ_Main.h"


#include "StringTable.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8





void EQ_Main::doLearn()   // 0x0047ea1f
{
    char buf[128];
    trainMsg msg;   // message 0x4140: train this skill (or language)
    int isLanguage;
    int isNewSkill = 0;

    short index;

    short slot = GmTeachableSkills[SelectedSkillIndex];
    if (slot > 99) {
        if (BitchCanTrain(g_pCharInfo,   // 0x004efc95
                         GuildmasterSkills[slot], 1, slot - 100) == 0)
            return;
        index = (short)(GmTeachableSkills[SelectedSkillIndex] - 100);
        isLanguage = 1;
    } else {
        if (BitchCanTrain(g_pCharInfo,   // 0x004efc95
                         GuildmasterSkills[slot], 0, slot) == 0)
            return;
        index = (short)GmTeachableSkills[SelectedSkillIndex];
        isLanguage = 0;
        if ((short)(g_pCharInfo->*(short (EQ_Character::*)(unsigned char))&EQ_Character::HasSkill)((unsigned char)GmTeachableSkills[SelectedSkillIndex]) == 0)   // 0x004b9f08 (definer takes int; the caller's unsigned char kept)
            isNewSkill = 1;
    }

    int skillIndex = (int)index;
    int trainingCost = CostToTrain(g_pCharInfo, isLanguage,
                                    PriceRate, skillIndex);

    if (trainingCost > ((g_pCharInfo->Platinum * 10
                         + g_pCharInfo->Gold) * 10
                         + g_pCharInfo->Silver) * 10
                         + g_pCharInfo->Copper) {
        build_token_string_PARAM(buf, (int)(STR_TELLS_YOU_YOU_CANNOT_AFFORD_THE_TRAINING), (char*)(g_pEverQuest->trimName(g_pGMSpawn->Name)), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x00537d39 */;
        g_pEverQuest->dsp_chat(buf, 0x111, 1); // 0x00537f99
    } else {
        if (trainingCost != 0)
            HandleMoney(g_pCharInfo, trainingCost);   // 0x004f2e27

        msg.gMasterId = (short)g_pGMSpawn->SpawnId;
        msg.language = isLanguage;
        msg.skill = skillIndex;
        send_message((int)&g_world, OP_GMTrainSkill, (char*)&msg, sizeof(msg), 1);   // 0x0054e51a

        if (isNewSkill != 0) {
            g_pCharInfo->Skills[GmTeachableSkills[SelectedSkillIndex]] =
                SkillDict[GmTeachableSkills[SelectedSkillIndex]]->MinLevel[g_pCharInfo->Class];
            g_pCharInfo->PracticePoints--;
            build_token_string_PARAM(buf, (int)(STR_TELLS_YOU_YOU_HAVE_LEARNED_THE), (char*)(g_pEverQuest->trimName(g_pGMSpawn->Name)), (char*)(g_pStringTable->getString(SkillDict[GmTeachableSkills[SelectedSkillIndex]]->nName, 0)), 0, 0, 0, 0, 0, 0, 0) /* 0x00537d39 */ /* 0x00550efe */;   // 0x007f9490
            g_pEverQuest->dsp_chat(buf, 0x111, 1); // 0x00537f99
            NeedsRedraw = 1;

            int skillCount = 0;
            for (int i = 0; i < 100; i++) GmKnownSkills[i] = -1;
            short sv = 0;
            do {
                if ((short)(g_pCharInfo->*(short (EQ_Character::*)(unsigned char))&EQ_Character::HasSkill)((unsigned char)sv) != 0) {   // 0x004b9f08 (definer takes int; the caller's unsigned char kept)
                    int idx = (short)skillCount;
                    skillCount++;
                    GmKnownSkills[idx] = sv;
                }
                sv++;
            } while (sv < 100);
            short cur = 0;
            do {
                if (g_pCharInfo->Languages[cur] > 0) {
                    short val = (short)(cur + 100);
                    GmKnownSkills[(short)skillCount] = val;
                    skillCount++;
                }
                cur++;
            } while (cur < 0x20);
            GmKnownCount = (int)(char)skillCount;
        } else {
            short skillId = GmTeachableSkills[SelectedSkillIndex];
            if (skillId > 99) {
                if (g_pCharInfo->Languages[skillId - 100] == 0) {
                    build_token_string_PARAM(buf, (int)(STR_TELLS_YOU_YOU_HAVE_LEARNED_THE), (char*)(g_pEverQuest->trimName(g_pGMSpawn->Name)), (char*)(g_pEverQuest->GetLangDesc(GmTeachableSkills[SelectedSkillIndex] - 100)), 0, 0, 0, 0, 0, 0, 0) /* 0x00537d39 */ /* 0x0052d997 */;
                } else {
                    build_token_string_PARAM(buf, (int)(STR_TELLS_YOU_YOU_HAVE_INCREASED_YOUR_FLUENCY), (char*)(g_pEverQuest->trimName(g_pGMSpawn->Name)), (char*)(g_pEverQuest->GetLangDesc(GmTeachableSkills[SelectedSkillIndex] - 100)), 0, 0, 0, 0, 0, 0, 0) /* 0x00537d39 */ /* 0x0052d997 */;
                }
                g_pEverQuest->dsp_chat(buf, 0x111, 1); // 0x00537f99
                g_pCharInfo->PracticePoints--;
                g_pCharInfo->Languages[GmTeachableSkills[SelectedSkillIndex] - 100]++;
            } else {
                g_pCharInfo->PracticePoints--;
                g_pCharInfo->Skills[GmTeachableSkills[SelectedSkillIndex]]++;
                build_token_string_PARAM(buf, (int)(STR_TELLS_YOU_YOU_HAVE_INCREASED_YOUR_SKILL), (char*)(g_pEverQuest->trimName(g_pGMSpawn->Name)), (char*)(g_pStringTable->getString(SkillDict[GmTeachableSkills[SelectedSkillIndex]]->nName, 0)), 0, 0, 0, 0, 0, 0, 0) /* 0x00537d39 */ /* 0x00550efe */;   // 0x007f9490
                g_pEverQuest->dsp_chat(buf, 0x111, 1); // 0x00537f99
            }
            NeedsRedraw = 1;
        }
        Activate();
    }
}
