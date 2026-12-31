
// 0x004ef9e6 GetMaxSkill (PPC's GetMaxSkill(EQ_PC*, short), the same arguments; ours was GetClassSkillCap, and before that the label and the file said GetSkillLimit2)
#include "SkillManager.h"
#include "EQ_PC.h"

extern "C" int __cdecl GetMaxSkill(EQ_PC* charData, short skillId)   // 0x004ef9e6
{
    if (!charData) return 0;
    if (charData->Expansions & 0x1f) {
        unsigned char classIdx = charData->Class;
        SkillManager* table = SkillDict[skillId];
        return table->SkillCapsPost50[classIdx];
    }
    {
        unsigned char classIdx = charData->Class;
        SkillManager* table = SkillDict[skillId];
        return table->SkillCapsPre50[classIdx];
    }
}
