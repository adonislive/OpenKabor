// 0x0052eb69 CEverQuest_GetTitleDesc
// Source shape, by the goto-hoist rule (the second-to-last source case OWNS the merge, the LAST source
// case SINKS). Make case 7 (0x975) SECOND-to-last by adding a duplicate `case 5: GS(0x970)` as the
// LAST source case. If c2 merges case 5 into case 3's early 0x970 body, the "sink" lands on a shared
// body (harmless) and case 7 owns the merge with all six bodies (0x970..0x975) intact before it.

#include "StringTable.h"
#include "EQ_Character.h"   // the constants this file now names

#define GS(n) (int)g_pStringTable->getString((n), 0) // 0x007f9490; 0x00550efe

#include "CEverQuest.h"
char* CEverQuest::GetTitleDesc(short classId, int type, unsigned char gender)   // 0x0052eb69
{
    if (type == 1) {
        if (gender == GENDER_MALE) return (char*)(GS(STR_BARON));
        if (gender == GENDER_FEMALE) return (char*)(GS(STR_BARONESS));
        return " ";   // 0x005fbefc
    }
    if (type == 2) {
        if (gender == GENDER_MALE) goto switchA;
        if (gender == GENDER_FEMALE) goto switchB;
        return " ";   // 0x005fbefc
    }
    if (type != 3) return " ";   // 0x005fbefc
    switch ((int)classId) {
    case CLASS_PALADIN: case CLASS_SHADOWKNIGHT:
        if (gender == GENDER_MALE) return (char*)(GS(STR_DUKE));
        if (gender == GENDER_FEMALE) return (char*)(GS(STR_DUCHESS));
        break;
    case CLASS_DRUID: case CLASS_SHAMAN: case CLASS_BEASTLORD: return (char*)(GS(STR_ELDER));
    case CLASS_ROGUE: return (char*)(GS(STR_MARAUDER));
    case CLASS_WARRIOR: return (char*)(GS(STR_MARSHALL));
    case CLASS_RANGER:
        if (gender == GENDER_MALE) return (char*)(GS(STR_HUNTER));
        if (gender == GENDER_FEMALE) return (char*)(GS(STR_HUNTRESS));
        break;
    case CLASS_BARD:
        if (gender == GENDER_MALE) return (char*)(GS(STR_IMPRESARIO));
        if (gender == GENDER_FEMALE) return (char*)(GS(STR_MUSE));
        break;
    case CLASS_WIZARD: case CLASS_MAGICIAN: case CLASS_ENCHANTER: return (char*)(GS(STR_SAGE));
    case CLASS_NECROMANCER: return (char*)(GS(STR_LICH));
    case CLASS_MONK: return (char*)(GS(STR_SENSEI));
    case CLASS_CLERIC: return (char*)(GS(STR_EXARCH));
    }
    return " ";   // 0x005fbefc
switchB:
    switch ((int)classId) {
    case CLASS_PALADIN: case CLASS_SHADOWKNIGHT: return (char*)(GS(STR_LADY));
    case CLASS_CLERIC: case CLASS_DRUID: case CLASS_SHAMAN: case CLASS_BEASTLORD: return (char*)(GS(STR_VENERABLE));
    case CLASS_WARRIOR: case CLASS_RANGER: case CLASS_BARD: case CLASS_ROGUE: return (char*)(GS(STR_VETERAN));
    case CLASS_WIZARD: case CLASS_MAGICIAN: case CLASS_ENCHANTER: return (char*)(GS(STR_MISTRESS));
    case CLASS_NECROMANCER: return (char*)(GS(STR_SAGE));
    case CLASS_MONK: return (char*)(GS(STR_SISTER));
    }
    return " ";   // 0x005fbefc
switchA:
    switch ((int)classId) {
    case CLASS_PALADIN: return (char*)(GS(STR_SIR));
    case CLASS_CLERIC: case CLASS_DRUID: case CLASS_SHAMAN: case CLASS_BEASTLORD: return (char*)(GS(STR_VENERABLE));
    case CLASS_WARRIOR: case CLASS_RANGER: case CLASS_BARD: case CLASS_ROGUE: return (char*)(GS(STR_VETERAN));
    case CLASS_WIZARD: case CLASS_MAGICIAN: case CLASS_ENCHANTER: return (char*)(GS(STR_MASTER));
    case CLASS_NECROMANCER: return (char*)(GS(STR_SAGE));
    case CLASS_MONK: return (char*)(GS(STR_BROTHER));
    case CLASS_SHADOWKNIGHT: return (char*)(GS(STR_SIR));
    }
    return " ";   // 0x005fbefc
}
