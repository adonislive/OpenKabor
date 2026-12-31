
// 0x004bbe66 EQ_Character_GetClassDesc
// Our code's name. Mac (__ZN12EQ_Character5ClassEs), PPC (Class__12EQ_CharacterFs) and MMOBUGS's list (EQClasses.cpp:3997)
// call it Class, which EQ_Character can't take: it has a field Class (EQ_Character.h:593), read below. The file sat in
// functions/CEverQuest with the label CEverQuest__GetClassDesc; CEverQuest::GetClassDesc 0x0052d5f1 is another function.
#include <string.h>  // strcpy (the real C runtime header)
#include "EQ_Character.h"


#include "StringTable.h"
// Left on purpose (measured): 1 hard-coded address below stays a number -- written by name, each changes this function's code (staged compile, relocations resolved).
extern "C" char g_0x0063d8ac[];   // 0x0063d8ac, its own symbol


int EQ_Character::GetClassDesc(unsigned short classID) {   // 0x004bbe66 (this = the character)
    int result;
    if (classID == 0xFFFF) {
        classID = Class;
    }
    switch ((int)(short)classID) {
    case CLASS_WARRIOR: result = (int)g_pStringTable->getString(STR_WARRIOR, 0); goto do_strcpy; // 0x007f9490; 0x00550efe
    case CLASS_CLERIC: result = (int)g_pStringTable->getString(STR_CLERIC, 0); goto do_strcpy; // 0x007f9490; 0x00550efe
    case CLASS_PALADIN: result = (int)g_pStringTable->getString(STR_PALADIN, 0); goto do_strcpy; // 0x007f9490; 0x00550efe
    case CLASS_SHADOWKNIGHT: result = (int)g_pStringTable->getString(STR_SHADOW_KNIGHT, 0); goto do_strcpy; // 0x007f9490; 0x00550efe
    case CLASS_RANGER: result = (int)g_pStringTable->getString(STR_RANGER, 0); goto do_strcpy; // 0x007f9490; 0x00550efe
    case CLASS_DRUID: result = (int)g_pStringTable->getString(STR_DRUID, 0); goto do_strcpy; // 0x007f9490; 0x00550efe
    case CLASS_MONK: result = (int)g_pStringTable->getString(STR_MONK, 0); goto do_strcpy; // 0x007f9490; 0x00550efe
    case CLASS_BARD: result = (int)g_pStringTable->getString(STR_BARD, 0); goto do_strcpy; // 0x007f9490; 0x00550efe
    case CLASS_ROGUE: result = (int)g_pStringTable->getString(STR_ROGUE, 0); goto do_strcpy; // 0x007f9490; 0x00550efe
    case CLASS_SHAMAN: result = (int)g_pStringTable->getString(STR_SHAMAN, 0); goto do_strcpy; // 0x007f9490; 0x00550efe
    case CLASS_NECROMANCER: result = (int)g_pStringTable->getString(STR_NECROMANCER, 0); goto do_strcpy; // 0x007f9490; 0x00550efe
    case CLASS_WIZARD: result = (int)g_pStringTable->getString(STR_WIZARD, 0); goto do_strcpy; // 0x007f9490; 0x00550efe
    case CLASS_MAGICIAN: result = (int)g_pStringTable->getString(STR_MAGICIAN, 0); goto do_strcpy; // 0x007f9490; 0x00550efe
    case CLASS_ENCHANTER: result = (int)g_pStringTable->getString(STR_ENCHANTER, 0); goto do_strcpy; // 0x007f9490; 0x00550efe
    case CLASS_BEASTLORD: result = (int)g_pStringTable->getString(STR_BEASTLORD, 0); // 0x007f9490; 0x00550efe
    do_strcpy:
        strcpy(g_0x0063d8ac, (const char*)result);  // 0x005c63c0; 0x0063d8ac
        return 0x0063d8ac;
    case CLASS_MERCHANT: return (int)g_pStringTable->getString(STR_MERCHANT, 0); // 0x007f9490; 0x00550efe
    case CLASS_BANKER: return (int)g_pStringTable->getString(STR_BANKER, 0); // 0x007f9490; 0x00550efe
    case CLASS_WARRIOR_GM: return (int)g_pStringTable->getString(STR_WARRIOR_GM, 0); // 0x007f9490; 0x00550efe
    case CLASS_CLERIC_GM: return (int)g_pStringTable->getString(STR_CLERIC_GM, 0); // 0x007f9490; 0x00550efe
    case CLASS_PALADIN_GM: return (int)g_pStringTable->getString(STR_PALADIN_GM, 0); // 0x007f9490; 0x00550efe
    case CLASS_SHADOWKNIGHT_GM: return (int)g_pStringTable->getString(STR_SHADOWKNIGHT_GM, 0); // 0x007f9490; 0x00550efe
    case CLASS_RANGER_GM: return (int)g_pStringTable->getString(STR_RANGER_GM, 0); // 0x007f9490; 0x00550efe
    case CLASS_DRUID_GM: return (int)g_pStringTable->getString(STR_DRUID_GM, 0); // 0x007f9490; 0x00550efe
    case CLASS_MONK_GM: return (int)g_pStringTable->getString(STR_MONK_GM, 0); // 0x007f9490; 0x00550efe
    case CLASS_BARD_GM: return (int)g_pStringTable->getString(STR_BARD_GM, 0); // 0x007f9490; 0x00550efe
    case CLASS_ROGUE_GM: return (int)g_pStringTable->getString(STR_ROGUE_GM, 0); // 0x007f9490; 0x00550efe
    case CLASS_SHAMAN_GM: return (int)g_pStringTable->getString(STR_SHAMAN_GM, 0); // 0x007f9490; 0x00550efe
    case CLASS_NECROMANCER_GM: return (int)g_pStringTable->getString(STR_NECROMANCER_GM, 0); // 0x007f9490; 0x00550efe
    case CLASS_WIZARD_GM: return (int)g_pStringTable->getString(STR_WIZARD_GM, 0); // 0x007f9490; 0x00550efe
    case CLASS_MAGICIAN_GM: return (int)g_pStringTable->getString(STR_MAGICIAN_GM, 0); // 0x007f9490; 0x00550efe
    case CLASS_ENCHANTER_GM: return (int)g_pStringTable->getString(STR_ENCHANTER_GM, 0); // 0x007f9490; 0x00550efe
    case CLASS_BEASTLORD_GM: return (int)g_pStringTable->getString(STR_BEASTLORD_GM, 0); // 0x007f9490; 0x00550efe
    default: return (int)g_pStringTable->getString(STR_UNKNOWN, 0); // 0x007f9490; 0x00550efe
    }
}
