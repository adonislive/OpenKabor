#include "EQ_HSlider2.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQ_Container.h"
#include "EQ_Equipment.h"
#include "EQ_Item.h"
// 0x004c3988 EQ_Character_AutoEat
// It takes unsigned char, as Mac, PPC and MMOBUGS declare it (ours took bool).
// Test: EQ_Character_AutoEat (0x004c3988) - 626B, thiscall, EBX=zero/j ESI=item EDI=sub

extern "C" {
    extern int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays); World (defined in CEverQuest_data.cpp)
    void __cdecl send_message(int, int, int, int, int);  // 0x0054e51a; send_message/OpCode
}

#define VF virtual void
#undef VF

#include "EQ_Character.h"
#include "EQ_Main.h"
#include "Packets.h"   // foodItem, message 0x4156 out

int EQ_Character::AutoEat(unsigned char isThirst)
{
    foodItem msg;   // message 0x4156: the item just consumed from this slot (foodwater 1 or 2)
    short i;
    short j;
    EQ_Item* item;
    EQ_Equipment* sub;
    int base;
    EQ_Character* self = this;

    if (g_pEQMain != 0)
        g_pEQMain->NeedsRedraw = 1;

    for (i = 0x16; i <= 0x1d; i = i + 1) {
        j = 0;
        item = self->Inventory[i];
        if (item != 0 && item->Type == 0) {
            if (isThirst) {
                if (((EQ_Equipment*)item)->Skill == 0xe)
                    goto OUTER_FOOD;
            } else if (((EQ_Equipment*)item)->Skill == 0xf)
                goto OUTER_DRINK;
            continue;
        }
        if (self->Inventory[i] == 0)
            continue;
        if (item->Type != 1)
            continue;
        {
            while (j < (short)(unsigned short)((EQ_Container*)item)->Capacity) {
                sub = (EQ_Equipment*)(((EQ_Container*)item)->items[j]);
                if (sub != 0 && sub->Type == 0) {
                    if (isThirst) {
                        if (sub->Skill == 0xe)
                            goto INNER_FOOD;
                    } else if (sub->Skill == 0xf)
                        goto INNER_DRINK;
                }
                j = j + 1;
            }
        }
    }
    return 0;

INNER_FOOD:
    if (g_pHSlider2 != 0 && g_pHSlider2->Active != 0 &&
        g_pHSlider2->ItemPtr != 0 &&
        (int)*g_pHSlider2->ItemPtr == (int)((EQ_Container*)item)->items[j])
        g_pHSlider2->Deactivate();
    msg.to = -1;
    msg.from = (int)j + (i + 3) * 10;
    msg.qty = -1;
    msg.foodwater = 1;
    goto INNER_CHARGE;

INNER_DRINK:
    if (g_pHSlider2 != 0 && g_pHSlider2->Active != 0 &&
        g_pHSlider2->ItemPtr != 0 &&
        (int)*g_pHSlider2->ItemPtr == (int)((EQ_Container*)item)->items[j])
        g_pHSlider2->Deactivate();
    msg.to = -1;
    msg.from = (int)j + (i + 3) * 10;
    msg.qty = -1;
    msg.foodwater = 2;
INNER_CHARGE:
    if (sub->StackCount == 1) {
        ::operator delete(((EQ_Container*)item)->items[j]);  // 0x005c63b3
        ((EQ_Container*)item)->items[j] = 0;
        goto LAB_bd8;
    }
    sub->StackCount -= 1;
    goto LAB_bd8;

OUTER_FOOD:
    if (g_pHSlider2 != 0 && g_pHSlider2->Active != 0 &&
        g_pHSlider2->ItemPtr != 0 &&
        (int)*g_pHSlider2->ItemPtr == (int)self->Inventory[i])
        g_pHSlider2->Deactivate();
    msg.to = -1;
    msg.qty = -1;
    msg.from = i;
    msg.foodwater = 1;
    goto OUTER_CHARGE;

OUTER_DRINK:
    if (g_pHSlider2 != 0 && g_pHSlider2->Active != 0 &&
        g_pHSlider2->ItemPtr != 0 &&
        (int)*g_pHSlider2->ItemPtr == (int)self->Inventory[i])
        g_pHSlider2->Deactivate();
    msg.to = -1;
    msg.qty = -1;
    msg.from = i;
    msg.foodwater = 2;
OUTER_CHARGE:
    if (((EQ_Equipment*)item)->StackCount == 1) {
        ::operator delete(((void*)self->Inventory[i]));  // 0x005c63b3
        self->Inventory[i] = 0;
        goto LAB_bd8;
    }
    ((EQ_Equipment*)item)->StackCount -= 1;
LAB_bd8:
    send_message((int)&g_world, OP_Consume, (int)&msg, sizeof(msg), 1);   // 0x0054e51a
    return 1;
}
