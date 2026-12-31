// 0x004eff2d LevelUpAffects (Mac's and PPC's name is buff_me(EQ_PC*, int), the same arguments; ours stays, since buff_me does not say that it sets the new level, mana and HP and prints "You are now level")

#include <stdlib.h>  // _itoa (the real C runtime header)
#include "StringTable.h"   // the constants this file now names
extern "C" int g_0x00806154;          // itoa output buffer global


#include "EQ_Character.h"

#include "CEverQuest.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
#include "EQ_PC.h"
int __cdecl setSkillsByLevel(EQ_PC* playerData);   // 0x004effec setSkillsByLevel (definer's C++ declaration)

#pragma optimize("y", off)
// 0x004eff2d
int LevelUpAffects(EQ_PC* CharInfo, int newLevel)   // 0x004eff2d (was g_0x004eff2d; Mac's and PPC's buff_me is noted at :1)
{
    char chatMessage[512];

    CharInfo->Level = (unsigned char)newLevel;
    if ((unsigned char)newLevel > CharInfo->HighestLevel)
        CharInfo->HighestLevel = (unsigned char)newLevel;

    CharInfo->Mana = CharInfo->Max_Mana(); // 0x004b9483
    CharInfo->CurHPWithoutItems = CharInfo->Max_HP(0); // 0x004b92ec
    CharInfo->PracticePoints = 0;

    if (CharInfo->Deity != DEITY_MNPC) {
        build_token_string_PARAM((char*)(chatMessage), (int)(STR_YOU_ARE_NOW_LEVEL_LEVEL_UP), (char*)(_itoa(newLevel, (char*)(&g_0x00806154), 10)), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x005d65ab */;
        g_pEverQuest->dsp_chat(chatMessage); // 0x005380fd
    }

    g_pEverQuest->SetOverlaysRedraw(1); // 0x00528b83

    if (CharInfo->Deity != DEITY_MNPC) {
        setSkillsByLevel(CharInfo);   // 0x004effec
    }

    return 1;
}
#pragma optimize("y", on)
