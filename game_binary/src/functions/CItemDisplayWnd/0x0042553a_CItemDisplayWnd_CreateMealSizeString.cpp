#include "EQ_Equipment.h"
#include <stdio.h>  // sprintf (the real C runtime header)
#include "CItemDisplayWnd.h"
// 0x0042553a CItemDisplayWnd_CreateMealSizeString  381B
// Mac (__ZN15CItemDisplayWnd20CreateMealSizeStringEP12EQ_Equipment), PPC (CreateMealSizeString__15CItemDisplayWndFP12EQ_Equipment)
// and MMOBUGS's list (EQClasses.h:2533); ours: GetItemLevelDescription. For food (skill 0x0e) and drink (0x0f) it gives
// "This is a snack / meal / ..." by the item's duration, else an empty string. Caller: SetItem 0x00423640.
// Originally __thiscall member of CItemDisplayWnd (this is unused)
// 2 stack args: hidden return ptr (CXStr*), equipment ptr -> RET 0x8

#include "Interlocked.h"

extern "C" int g_0x0062ffe0;     // EmptyString global



#include "StringTable.h"


#include "CXStr.h"


CXStr CItemDisplayWnd::CreateMealSizeString(EQ_Equipment* equipment)   // 0x0042553a
{
    CXStr local((const char*)&g_0x0062ffe0);

    unsigned char itemType = equipment->Skill;
    if (itemType == 0x0e || itemType == 0x0f) {
        int itemLevel = equipment->CastTime;
        char buf[256];
        char* fmt;
        if (itemType == 0x0e) {
            if (itemLevel < 6)         fmt = g_pStringTable->getString(STR_THIS_IS_A_SNACK, 0); // 0x007f9490; 0x00550efe
            else if (itemLevel < 0x15) fmt = g_pStringTable->getString(STR_THIS_IS_A_MEAL, 0); // 0x007f9490; 0x00550efe
            else if (itemLevel < 0x1f) fmt = g_pStringTable->getString(STR_THIS_IS_A_HEARTY_MEAL, 0); // 0x007f9490; 0x00550efe
            else if (itemLevel < 0x29) fmt = g_pStringTable->getString(STR_THIS_IS_A_BANQUET_SIZE_MEAL, 0); // 0x007f9490; 0x00550efe
            else if (itemLevel < 0x33) fmt = g_pStringTable->getString(STR_THIS_MEAL_IS_A_FEAST, 0); // 0x007f9490; 0x00550efe
            else if (itemLevel < 0x3d) fmt = g_pStringTable->getString(STR_THIS_IS_AN_ENDURING_MEAL, 0); // 0x007f9490; 0x00550efe
            else                       fmt = g_pStringTable->getString(STR_THIS_IS_A_MIRACULOUS_MEAL, 0); // 0x007f9490; 0x00550efe
            sprintf(buf, fmt);  // 0x005c5f6c
        } else if (itemType == 0x0f) {
            if (itemLevel < 6)         fmt = g_pStringTable->getString(STR_THIS_IS_A_WHISTLE_WETTER, 0); // 0x007f9490; 0x00550efe
            else if (itemLevel < 0x15) fmt = g_pStringTable->getString(STR_THIS_IS_A_DRINK, 0); // 0x007f9490; 0x00550efe
            else if (itemLevel < 0x1f) fmt = g_pStringTable->getString(STR_THIS_IS_A_REFRESHING_DRINK, 0); // 0x007f9490; 0x00550efe
            else if (itemLevel < 0x29) fmt = g_pStringTable->getString(STR_THIS_IS_A_LASTING_DRINK, 0); // 0x007f9490; 0x00550efe
            else if (itemLevel < 0x33) fmt = g_pStringTable->getString(STR_THIS_IS_A_FLOWING_DRINK, 0); // 0x007f9490; 0x00550efe
            else if (itemLevel < 0x3d) fmt = g_pStringTable->getString(STR_THIS_IS_AN_ENDURING_DRINK, 0); // 0x007f9490; 0x00550efe
            else                       fmt = g_pStringTable->getString(STR_THIS_IS_A_MIRACULOUS_DRINK, 0); // 0x007f9490; 0x00550efe
            sprintf(buf, fmt);  // 0x005c5f6c
        }
        local += (const char*)buf;
        local += "<BR>";   // 0x005fb35c
    }

    return local;
}
