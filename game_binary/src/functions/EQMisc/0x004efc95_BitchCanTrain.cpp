class EQ_PC;
#include "EQPlayer.h"
// 0x004efc95 BitchCanTrain
// Free, as Mac and PPC have it; the label and the file said EQ_PC_BitchCanTrain. Its old recipe note: E10: decompile skill-arm shape (if(0<field_98){skillLogic} fall-out copyB)
// copyA inline struct1 (pinned early), copyB struct2 at the skill-arm FALL-OUT (end), so the skill middle
// (0x3280/0x3281/0x3282/0x3283) lays in original order instead of copyB splitting it. struct2 keeps copyA pinned.

#include "SkillManager.h"

extern "C" int  checkLang(EQ_PC* charInfo, int skillId);          // 0x004ef555; checkLang
int __cdecl TradeSkill(int skillId);                              // 0x004ef2aa (PPC TradeSkill__Fi)
class EQ_PC;
extern "C" int  GetMaxSkill(EQ_PC* charInfo, int skillId);          // 0x004ef9e6


#include "CEverQuest.h"


#include "StringTable.h"


#include "EQ_PC.h"
#include "EQMisc.h"   // token_string_to_client 0x004ef3bd

extern "C" int BitchCanTrain(EQ_PC* CharInfo, int currentSkillLevel, int isLanguage, int skillId)   // 0x004efc95
{
    char messageBuffer[256];
    EQ_PC* self;
    short w;
    int limit;

    if (skillId == -1) {
        build_token_string_PARAM((char*)(messageBuffer), (int)(STR_TELLS_YOU_I_DONT_KNOW_THAT), (char*)(g_pEverQuest->trimName(g_pGMSpawn->Name)), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x00537d39 */;
        g_pEverQuest->dsp_chat(messageBuffer); // 0x005380fd
        return 0;
    }

    if (isLanguage != 0) {
        self = CharInfo;
        if (checkLang(self, skillId) == 0) {   // 0x004ef555
            build_token_string_PARAM((char*)(messageBuffer), (int)(STR_TELLS_YOU_YOU_ARE_NOT_EXPERIENCED), (char*)(g_pEverQuest->trimName(g_pGMSpawn->Name)), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x00537d39 */;
            g_pEverQuest->dsp_chat(messageBuffer); // 0x005380fd
            return 0;
        }
        if (self->PracticePoints <= 0) {                      // noPractices COPY-A (struct1, inline, pinned early)
            build_token_string_PARAM((char*)(messageBuffer), (int)(STR_TELLS_YOU_YOU_DONT_HAVE_ANY), (char*)(g_pEverQuest->trimName(g_pGMSpawn->Name)), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x00537d39 */;
            g_pEverQuest->dsp_chat(messageBuffer); // 0x005380fd
            return 0;
        }
        {
            unsigned char lv = self->Languages[skillId];
            if (lv == 100) {
                build_token_string_PARAM((char*)(messageBuffer), (int)(STR_TELLS_YOU_YOU_ARE_ALREADY_FLUENT), (char*)(g_pEverQuest->trimName(g_pGMSpawn->Name)), (char*)g_pEverQuest->GetLangDesc(skillId), 0, 0, 0, 0, 0, 0, 0) /* 0x00537d39 */ /* 0x0052d997 */;
                g_pEverQuest->dsp_chat(messageBuffer); // 0x005380fd
                return 0;
            }
            if ((int)lv < currentSkillLevel) goto retOne;
            build_token_string_PARAM((char*)(messageBuffer), (int)(STR_TELLS_YOU_YOU_ARE_MORE_FLUENT), (char*)(g_pEverQuest->trimName(g_pGMSpawn->Name)), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x00537d39 */;
            g_pEverQuest->dsp_chat(messageBuffer); // 0x005380fd
            return 0;
        }
    } else {
        if (TradeSkill(skillId)) {
            self = CharInfo;
            short sv = self->Skills[skillId];
            if (sv != 0xfe && sv > 0x14) {
                token_string_to_client(self, (int)(STR_YOU_MUST_LEARN_ADVANCED_TRADE_SKILLS), (int)(0xd), (short)(0));
                return 0;
            }
        }
        self = CharInfo;
        if (self->PracticePoints <= 0) {
            build_token_string_PARAM((char*)(messageBuffer), (int)(STR_TELLS_YOU_YOU_DONT_HAVE_ANY), (char*)(g_pEverQuest->trimName(g_pGMSpawn->Name)), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x00537d39 */;
            g_pEverQuest->dsp_chat(messageBuffer); // 0x005380fd
            return 0;
        }
        {
            if (self->Skills[skillId] == 0xff) {
                build_token_string_PARAM((char*)(messageBuffer), (int)(STR_TELLS_YOU_YOU_WILL_NEVER_BE), (char*)(g_pEverQuest->trimName(g_pGMSpawn->Name)), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x00537d39 */;
                g_pEverQuest->dsp_chat(messageBuffer); // 0x005380fd
                return 0;
            }
            {
                unsigned char reqLevel = SkillDict[skillId]->MinLevel[self->Class];
                if (reqLevel > self->Level) {
                    build_token_string_PARAM((char*)(messageBuffer), (int)(STR_TELLS_YOU_YOU_ARE_NOT_READY), (char*)(g_pEverQuest->trimName(g_pGMSpawn->Name)), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x00537d39 */;
                    g_pEverQuest->dsp_chat(messageBuffer); // 0x005380fd
                    return 0;
                }
            }
            if (self->AtSkillLimit(skillId) != 0 && self->Skills[skillId] != 0xfe) {
                // 0x3282 stringTable COPY 1 -- CanGoInBag-style sequential inline duplicate
                build_token_string_PARAM((char*)(messageBuffer), (int)(STR_TELLS_YOU_YOU_ARE_ALREADY_TRAINED), (char*)(g_pEverQuest->trimName(g_pGMSpawn->Name)), (char*)(g_pStringTable->getString(SkillDict[skillId]->nName, 0)), 0, 0, 0, 0, 0, 0, 0) /* 0x00537d39 */ /* 0x00550efe */;   // 0x007f9490
                g_pEverQuest->dsp_chat(messageBuffer); // 0x005380fd
                return 0;
            }
            w = self->Skills[skillId];
            limit = GetMaxSkill(self, skillId);   // 0x004ef9e6
            if (w >= limit && w != 0xfe) {
                // 0x3282 stringTable COPY 2 -- expect backward tail-merge onto COPY 1
                build_token_string_PARAM((char*)(messageBuffer), (int)(STR_TELLS_YOU_YOU_ARE_ALREADY_TRAINED), (char*)(g_pEverQuest->trimName(g_pGMSpawn->Name)), (char*)(g_pStringTable->getString(SkillDict[skillId]->nName, 0)), 0, 0, 0, 0, 0, 0, 0) /* 0x00537d39 */ /* 0x00550efe */;   // 0x007f9490
                g_pEverQuest->dsp_chat(messageBuffer); // 0x005380fd
                return 0;
            }
            if (w < currentSkillLevel) goto retOne;
            if (w != 0xfe) goto emit3283;
            goto retOne;
emit3283:
            build_token_string_PARAM((char*)(messageBuffer), (int)(STR_MORE_SKILLED_THAN_I), (char*)(g_pEverQuest->trimName(g_pGMSpawn->Name)), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x00537d39 */;
            g_pEverQuest->dsp_chat(messageBuffer); // 0x005380fd
            return 0;
        }
    }
retOne:
    return 1;
}
