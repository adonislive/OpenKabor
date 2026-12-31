#include "EQ_Equipment.h"
#include "CItemDisplayWnd.h"
// 0x0042516a CItemDisplayWnd_CreateRaceString
// Mac (__ZN15CItemDisplayWnd16CreateRaceStringEP12EQ_Equipment), PPC (CreateRaceString__15CItemDisplayWndFP12EQ_Equipment)
// and MMOBUGS's list (EQClasses.h:2535); ours: GetRaceCompatibilityString. It builds "Race:" and the three-letter code of
// each race in the item's race mask. Caller: SetItem 0x00423640.
// __stdcall returning CXStr by value (NRVO with SEH __EH_prolog)
// 1 declared param + hidden return slot -> RET 8

#include "Interlocked.h"

extern "C" int g_0x0062ffe0;     // EmptyString


#include "StringTable.h"


#include "CXStr.h"


CXStr CItemDisplayWnd::CreateRaceString(EQ_Equipment* equip)   // 0x0042516a
{
    CXStr local((const char*)&g_0x0062ffe0);
    int zero = 0;
    int raceIndex;
    int counter;

    local += (const char*)(g_pStringTable->getString(STR_RACE, (bool*)(zero))); // 0x007f9490; 0x00550efe
    counter = zero;
    raceIndex = zero;
    do {
        if (equip->Races & (1 << raceIndex)) {
            switch (raceIndex) {   // a bit position in the item's race mask (0 HUM .. 13 VAH), not a race id: the cases stay numbers
                case 0:  local.operator+=((const char*)(g_pStringTable->getString(STR_HUM, (bool*)(zero)))); break; // 0x007f9490; 0x00550efe
                case 1:  local.operator+=((const char*)(g_pStringTable->getString(STR_BAR, (bool*)(zero)))); break; // 0x007f9490; 0x00550efe
                case 2:  local.operator+=((const char*)(g_pStringTable->getString(STR_ERU, (bool*)(zero)))); break; // 0x007f9490; 0x00550efe
                case 3:  local.operator+=((const char*)(g_pStringTable->getString(STR_ELF, (bool*)(zero)))); break; // 0x007f9490; 0x00550efe
                case 4:  local.operator+=((const char*)(g_pStringTable->getString(STR_HIE, (bool*)(zero)))); break; // 0x007f9490; 0x00550efe
                case 5:  local.operator+=((const char*)(g_pStringTable->getString(STR_DEF, (bool*)(zero)))); break; // 0x007f9490; 0x00550efe
                case 6:  local.operator+=((const char*)(g_pStringTable->getString(STR_HEF, (bool*)(zero)))); break; // 0x007f9490; 0x00550efe
                case 7:  local.operator+=((const char*)(g_pStringTable->getString(STR_DWF, (bool*)(zero)))); break; // 0x007f9490; 0x00550efe
                case 8:  local.operator+=((const char*)(g_pStringTable->getString(STR_TRL, (bool*)(zero)))); break; // 0x007f9490; 0x00550efe
                case 9:  local.operator+=((const char*)(g_pStringTable->getString(STR_OGR, (bool*)(zero)))); break; // 0x007f9490; 0x00550efe
                case 10: local.operator+=((const char*)(g_pStringTable->getString(STR_HFL, (bool*)(zero)))); break; // 0x007f9490; 0x00550efe
                case 11: local.operator+=((const char*)(g_pStringTable->getString(STR_GNM, (bool*)(zero)))); break; // 0x007f9490; 0x00550efe
                case 12: local.operator+=((const char*)(g_pStringTable->getString(STR_IKS, (bool*)(zero)))); break; // 0x007f9490; 0x00550efe
                case 13: local.operator+=((const char*)(g_pStringTable->getString(STR_VAH, (bool*)(zero)))); break; // 0x007f9490; 0x00550efe
            }
            local += " ";   // 0x005fbefc
            counter++;
        }
        raceIndex++;
    } while (raceIndex + 1 <= 14);

    if (counter == zero) {
        local += (const char*)(g_pStringTable->getString(STR_NONE, (bool*)(zero))); // 0x007f9490; 0x00550efe
    } else if (counter >= 14) {
        local = (const char*)(g_pStringTable->getString(STR_RACE, (bool*)(zero))); // 0x007f9490; 0x00550efe
        local += "  ";   // 0x005fd450
        local += (const char*)(g_pStringTable->getString(STR_ALL, (bool*)(zero))); // 0x007f9490; 0x00550efe
    }

    return local;
}
