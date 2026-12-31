#include "EQ_Container.h"
#include "EQ_Equipment.h"

// 0x004f11a3 CanGoInBag
// __cdecl, EBP frame, EBX callee-saved (itemType in BL)


#include "StringTable.h"

#include "CEverQuest.h"

extern "C" int __cdecl CanGoInBag(EQ_Equipment* item, EQ_Container* container, int showErrorMessage)   // 0x004f11a3
{
    if (item == 0) return 0;
    if (container == 0) return 0;

    char itemType = (char)item->Type;
    if (itemType == 1) {
        if (showErrorMessage == 0) return 0;
        g_pEverQuest->dsp_chat( // 0x005380fd
            g_pStringTable->getString(STR_YOU_CANNOT_PLACE_CONTAINERS_IN_CONTAINERS, 0)); // 0x007f9490; 0x00550efe
        return 0;
    }

    if (item->Size > container->SizeCapacity) {
        if (showErrorMessage == 0) return 0;
        g_pEverQuest->dsp_chat( // 0x005380fd
            g_pStringTable->getString(STR_THAT_ITEM_IS_TOO_BIG_TO, 0)); // 0x007f9490; 0x00550efe
        return 0;
    }

    if (container->Combine == 2) {
        if (itemType != 0) {
            // err_3287 path #1 (THEN, fall-through after JZ_inverted = JNZ skip_to_else)
            if (showErrorMessage == 0) return 0;
            g_pEverQuest->dsp_chat( // 0x005380fd
                g_pStringTable->getString(STR_ONLY_ARROWS_MAY_GO_IN_A, 0)); // 0x007f9490; 0x00550efe
            return 0;
        }
        char ic = (char)item->Skill;
        if (ic != 0x1b && ic != 0x2b) {
            // err_3287 path #2 (duplicated, expect tail-merge to #1)
            if (showErrorMessage == 0) return 0;
            g_pEverQuest->dsp_chat( // 0x005380fd
                g_pStringTable->getString(STR_ONLY_ARROWS_MAY_GO_IN_A, 0)); // 0x007f9490; 0x00550efe
            return 0;
        }
    }

    if (container->Combine == 8) {
        if (itemType != 0 || item->Skill != 0x13) {
            if (showErrorMessage == 0) return 0;
            g_pEverQuest->dsp_chat( // 0x005380fd
                g_pStringTable->getString(STR_ONLY_AMMO_MAY_GO_IN_A, 0)); // 0x007f9490; 0x00550efe
            return 0;
        }
    }
    return 1;
}
