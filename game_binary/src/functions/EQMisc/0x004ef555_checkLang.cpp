#include "EQ_PC.h"
#include "EQMisc.h"   // langAllow
// 0x004ef555 checkLang (free, as Mac and PPC have it; the label and the file said EQ_PC_checkLang)
#pragma optimize("y", off)


extern "C" int __cdecl checkLang(EQ_PC* CharInfo, int languageId)   // 0x004ef555
{
    int canLearn = 0;
    if (CharInfo == 0 || languageId < 0 || languageId >= 0x19)
        return 0;
    {
        unsigned short race = (unsigned short)CharInfo->Race;
        int requiredLevel;
        if (race == RACE_IKSAR)
            requiredLevel = langAllow[languageId * 0xe + 13];
        else if (race == RACE_VAH_SHIR)
            requiredLevel = langAllow[languageId * 0xe + 14];
        else
            requiredLevel = langAllow[languageId * 0xe + race];

        unsigned char characterLevel = CharInfo->Level;
        canLearn = ((int)characterLevel >= requiredLevel) ? 1 : canLearn;
        if ((char)CharInfo->Class == CLASS_NECROMANCER) {
            if (characterLevel >= 8 && languageId == 0xc)
                canLearn = 1;
            if (characterLevel >= 0x14 && languageId == 0x11)
                canLearn = 1;
        }
        if ((char)CharInfo->Class == CLASS_WIZARD) {
            if (characterLevel >= 8 && languageId == 0xb)
                canLearn = 1;
        }
        if ((char)CharInfo->Class == CLASS_ENCHANTER) {
            if (languageId == 0xb)
                canLearn = 1;
        }
        if ((char)CharInfo->Class == CLASS_MAGICIAN) {
            if (characterLevel >= 8 && languageId == 0xb)
                canLearn = 1;
        }
    }
    return canLearn;
}
