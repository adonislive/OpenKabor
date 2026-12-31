
// 0x0043a7d2 CTrainWnd_GetSkillOrLanguageName
// MMOBUGS's list names it SkillName (EQClasses.cpp:2927); ours stays, since it says what that drops: for ids from 100 up
// it returns the language's description, not a skill's name.
#include "SkillManager.h"

#include "StringTable.h"

#include "CEverQuest.h"
#include "CTrainWnd.h"
char* CTrainWnd::GetSkillOrLanguageName(int skillId)   // 0x0043a7d2 (char*, as MMOBUGS's list types it; was int)
{
    if (skillId < 100) {
        return g_pStringTable->getString(SkillDict[skillId]->nName, 0); // 0x007f9490; 0x00550efe
    } else {
        return g_pEverQuest->GetLangDesc(skillId - 100); // 0x0052d997
    }
}
