#include "EQ_Container.h"
extern int g_0x0079975c; // g_zoneWeatherType
// 0x004ef773 CanDrop -- EQ::CanDrop(EQ_Item* item, int dropContext)

#include "EQ_Item.h"



#include "StringTable.h"


#include "CEverQuest.h"

class EQ_Item;   // parameter type of CanDrop (Mac / PPC)
// 0x004ef773
int CanDrop(EQ_Item* item, int dropContext)
{
    if (item == 0)
        return 0;

    if (g_0x0079975c != 0 && item->IsSpecialNoDrop() == 0)   // IsSpecialNoDrop 0x004cdfe9
        return 1;

    if (dropContext == 2) {
        if (item->NoDrop == 2) {
            g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_THAT_ITEM_CANNOT_BE_PLACED_IN, 0), 0xf, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
            return 0;
        }
        if (item->Type == 1) {
            int n = ((EQ_Container*)(item))->Capacity;
            for (int i = 0; i < n; i++) {
                if (((EQ_Container*)(item))->items[i] != 0 && ((EQ_Container*)(item))->items[i]->NoDrop == 2) {
                    g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_THAT_CONTAINER_CANNOT_BE_PLACED_IN, 0), 0xf, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
                    return 0;
                }
            }
        }
    }

    if (item->NoDrop == 0) {
        if (dropContext == 0)
            return 0;
        if (dropContext == 0x29a)
            return 0;
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_THAT_ITEM_CANNOT_BE_DROPPED_TRADED, 0), 0xf, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
        return 0;
    }

    if (item->Type == 1) {
        int n = ((EQ_Container*)(item))->Capacity;
        for (int i = 0; i < n; i++) {
            if (((EQ_Container*)(item))->items[i] != 0 && ((EQ_Container*)(item))->items[i]->NoDrop == 0) {
                if (dropContext == 0)
                    return 0;
                if (dropContext == 0x29a)
                    return 0;
                g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_THAT_CONTAINER_CANNOT_BE_DROPPED_TRADED, 0), 0xf, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
                return 0;
            }
        }
    }
    return 1;
}
