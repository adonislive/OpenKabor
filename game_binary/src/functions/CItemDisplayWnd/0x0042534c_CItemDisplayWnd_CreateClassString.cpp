#include "EQ_Equipment.h"
#include "EQ_Character.h"   // the constants this file now names
#include "CItemDisplayWnd.h"
// 0x0042534c CItemDisplayWnd_CreateClassString
// Mac (__ZN15CItemDisplayWnd17CreateClassStringEP12EQ_Equipment), PPC (CreateClassString__15CItemDisplayWndFP12EQ_Equipment)
// and MMOBUGS's list (EQClasses.h:2532); ours: GetClassThreeLetterCode, from MMOBUGS's eqgame.h:242, which gives this
// address as CEverQuest__GetClassThreeLetterCode (Mac and PPC have no such name). It builds "Class:" and the three-letter
// code of each class in the item's class mask. Caller: SetItem 0x00423640.
// __stdcall returning CXStr by value (NRVO with SEH __EH_prolog)
// mirror of solved twin 0x0042516a CreateRaceString

#include "Interlocked.h"

extern "C" int g_0x0062ffe0;     // EmptyString


#include "StringTable.h"


#include "CXStr.h"


CXStr CItemDisplayWnd::CreateClassString(EQ_Equipment* pc)   // 0x0042534c
{
    CXStr local((const char*)&g_0x0062ffe0);
    int zero = 0;
    int classIndex;
    int counter;

    local += (const char*)(g_pStringTable->getString(STR_CLASS, (bool*)(zero))); // 0x007f9490; 0x00550efe
    counter = zero;
    classIndex = zero;
    do {
        if (pc->Classes & (1 << classIndex)) {
            switch (classIndex) {
                case CLASS_WARRIOR - 1:  local.operator+=((const char*)(g_pStringTable->getString(STR_WAR, (bool*)(zero)))); break; // 0x007f9490; 0x00550efe
                case CLASS_CLERIC - 1:  local.operator+=((const char*)(g_pStringTable->getString(STR_CLR, (bool*)(zero)))); break; // 0x007f9490; 0x00550efe
                case CLASS_PALADIN - 1:  local.operator+=((const char*)(g_pStringTable->getString(STR_PAL, (bool*)(zero)))); break; // 0x007f9490; 0x00550efe
                case CLASS_SHADOWKNIGHT - 1:  local.operator+=((const char*)(g_pStringTable->getString(STR_SHD, (bool*)(zero)))); break; // 0x007f9490; 0x00550efe
                case CLASS_RANGER - 1:  local.operator+=((const char*)(g_pStringTable->getString(STR_RNG, (bool*)(zero)))); break; // 0x007f9490; 0x00550efe
                case CLASS_DRUID - 1:  local.operator+=((const char*)(g_pStringTable->getString(STR_DRU, (bool*)(zero)))); break; // 0x007f9490; 0x00550efe
                case CLASS_MONK - 1:  local.operator+=((const char*)(g_pStringTable->getString(STR_MNK, (bool*)(zero)))); break; // 0x007f9490; 0x00550efe
                case CLASS_BARD - 1:  local.operator+=((const char*)(g_pStringTable->getString(STR_BRD, (bool*)(zero)))); break; // 0x007f9490; 0x00550efe
                case CLASS_ROGUE - 1:  local.operator+=((const char*)(g_pStringTable->getString(STR_ROG, (bool*)(zero)))); break; // 0x007f9490; 0x00550efe
                case CLASS_SHAMAN - 1:  local.operator+=((const char*)(g_pStringTable->getString(STR_SHM, (bool*)(zero)))); break; // 0x007f9490; 0x00550efe
                case CLASS_NECROMANCER - 1: local.operator+=((const char*)(g_pStringTable->getString(STR_NEC, (bool*)(zero)))); break; // 0x007f9490; 0x00550efe
                case CLASS_WIZARD - 1: local.operator+=((const char*)(g_pStringTable->getString(STR_WIZ, (bool*)(zero)))); break; // 0x007f9490; 0x00550efe
                case CLASS_MAGICIAN - 1: local.operator+=((const char*)(g_pStringTable->getString(STR_MAG, (bool*)(zero)))); break; // 0x007f9490; 0x00550efe
                case CLASS_ENCHANTER - 1: local.operator+=((const char*)(g_pStringTable->getString(STR_ENC, (bool*)(zero)))); break; // 0x007f9490; 0x00550efe
                case CLASS_BEASTLORD - 1: local.operator+=((const char*)(g_pStringTable->getString(STR_BST, (bool*)(zero)))); break; // 0x007f9490; 0x00550efe
            }
            local += " ";   // 0x005fbefc
            counter++;
        }
        classIndex++;
    } while (classIndex + 1 <= 15);

    if (counter == zero) {
        local += (const char*)(g_pStringTable->getString(STR_NONE, (bool*)(zero))); // 0x007f9490; 0x00550efe
    } else if (counter >= 15) {
        local = (const char*)(g_pStringTable->getString(STR_CLASS, (bool*)(zero))); // 0x007f9490; 0x00550efe
        local += "  ";   // 0x005fd450
        local += (const char*)(g_pStringTable->getString(STR_ALL, (bool*)(zero))); // 0x007f9490; 0x00550efe
    }

    return local;
}
