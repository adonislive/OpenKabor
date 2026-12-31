
// 0x0049dc48 CRaid_HandleSetLootType
// MMOBUGS's list (EQClasses.cpp:3245) names it; Mac's and PPC's strings have no name for it. Ours was
// UpdateOptionsWindow, an overload of UpdateOptionsWindow 0x0049ea1c, which it calls last. It stores the loot type
// that message 0x4260 action 0x16 sends and clears LooterNames for types 1 and 2.


#include <string.h>  // memset (the real C runtime header)
#include "CRaid.h"
void CRaid::HandleSetLootType(int type)   // 0x0049dc48
{
    LootType = type;
    if (type == 1 || type == 2) {
        memset(LooterNames, 0, sizeof(LooterNames));  // 0x005c6810
    }
    UpdateOptionsWindow(); // 0x0049ea1c
}
