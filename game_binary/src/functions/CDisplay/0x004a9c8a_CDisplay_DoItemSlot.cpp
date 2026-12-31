#include "EQ_Item.h"

// 0x004a9c8a CDisplay_DoItemSlot
// Zeal at this address (Display::DoItemSlot, game_structures.h:1256), Mac (__ZN8CDisplay10DoItemSlotEP8EQPlayers) and PPC
// (DoItemSlot__8CDisplayFP8EQPlayers) name it; ours was UpdateEquipmentDisplay (the label also carried an old test tag).

#include <string.h>  // strcpy (the real C runtime header)
#include "CDisplay.h"
#include "EQ_PC.h"
#include "EQPlayer.h"
#include "EQPMInfo.h"
extern "C" char g_0x005fba28;



// 0x004a9c8a
void CDisplay::DoItemSlot(EQPlayer* entity, short slotId)
{
    int zero = 0;
    char primaryName[64];
    char secondaryName[64];
    char extraName[64];
    int flag1 = zero;
    int flag2 = zero;
    int flag3 = zero;

    ((int)strcpy((char*)((int)primaryName), (const char*)((int)&g_0x005fba28)));  // 0x005c63c0
    ((int)strcpy((char*)((int)secondaryName), (const char*)((int)&g_0x005fba28)));  // 0x005c63c0
    ((int)strcpy((char*)((int)extraName), (const char*)((int)&g_0x005fba28)));  // 0x005c63c0

    EQ_Item* p1 = g_pCharInfo->Inventory[13];
    if ((int)p1 != zero) {
        ((int)strcpy((char*)((int)primaryName), p1->IDFile));  // 0x005c63c0
        flag1 = 1;
    }
    EQ_Item* p2 = g_pCharInfo->Inventory[14];
    if ((int)p2 != zero) {
        ((int)strcpy((char*)((int)secondaryName), p2->IDFile));  // 0x005c63c0
        flag2 = 1;
    }
    EQ_Item* p3 = g_pCharInfo->Inventory[11];
    if ((int)p3 != zero) {
        ((int)strcpy((char*)((int)extraName), p3->IDFile));  // 0x005c63c0
        flag3 = 1;
    }

    if (slotId == 0xd) {
        if (entity->ActorInfo->Animation == 9) return;
        UpdateItemSlot(entity, 7, (int)primaryName);
        UpdateItemSlot(entity, 8, (int)secondaryName);
        if (flag1 == 0 && flag2 == 0 && flag3 != 0) {
            UpdateItemSlot(entity, 8, (int)extraName);
        }
    }
    if (slotId == 0xe) {
        if (entity->ActorInfo->Animation == 9) return;
        UpdateItemSlot(entity, 7, (int)primaryName);
        UpdateItemSlot(entity, 8, (int)secondaryName);
        if (flag1 == 0 && flag2 == 0 && flag3 != 0) {
            UpdateItemSlot(entity, 8, (int)extraName);
        }
    }
    if (slotId == 0xb) {
        if (flag3 != 0) {
            UpdateItemSlot(entity, 7, (int)&g_0x005fba28);
            UpdateItemSlot(entity, 8, (int)extraName);
        } else {
            UpdateItemSlot(entity, 7, (int)primaryName);
            UpdateItemSlot(entity, 8, (int)secondaryName);
        }
    }
}
