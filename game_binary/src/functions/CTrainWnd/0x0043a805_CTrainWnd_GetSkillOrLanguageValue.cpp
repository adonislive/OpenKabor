#include "EQ_PC.h"

// 0x0043a805 CTrainWnd_GetSkillOrLanguageValue
// MMOBUGS's list names it SkillValue (EQClasses.cpp:2930); ours stays, since it says what that drops: for ids from 100 up
// it returns the language's value, not a skill's.
// Need: mov eax,[esp+4]; mov ecx,[0x7f94e8]; cmp eax,0x64; jge ...
// Thiscall: ECX=this, but this unused. Compiler reuses ECX for global.


#include "CTrainWnd.h"
int CTrainWnd::GetSkillOrLanguageValue(int skillOrLanguageId)   // 0x0043a805
{
    if (skillOrLanguageId < 100) {
        return (int)g_pCharInfo->Skills[skillOrLanguageId];
    }
    return (int)g_pCharInfo->Languages[skillOrLanguageId - 100];
}
