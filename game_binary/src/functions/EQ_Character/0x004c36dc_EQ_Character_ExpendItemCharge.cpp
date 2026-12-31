#include "CDisplay.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQ_Item.h"
#include "EQ_Equipment.h"
// 0x004c36dc EQ_Character_ExpendItemCharge
// char member function, ECX=this, RET 8 cleans 2 stack args (skillId, spellId)

extern "C" int g_0x005fba28;   // emptyWeatherString (by-address)
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays); World (by-address)
#include "EQ_Main.h"

#include "EQMisc.h"
#include "Packets.h"   // moveItem, messages 0x412C / 0x4147 out
extern "C" void send_message(int world, int opcode, void* data, int size, int flag); // 0x0054e51a; send_message/OpCode


#include "EQ_Container.h"

#include "EQ_Character.h"

// It returns unsigned char, as MMOBUGS declares it (ours returned char).
unsigned char EQ_Character::ExpendItemCharge(short skillId, short spellId)
{
    short itemSlot;
    moveItem messageData;   // messages 0x4147 (a charge used) / 0x412C (the item gone)
    char foundItem;
    unsigned char charges;

    if (spellId != -1)
        foundItem = this->FindItemByRecord(spellId, (short*)((char*)&skillId + 2), &itemSlot);   // 0x004c34e4
    else
        foundItem = this->FindItemByClass((unsigned short)skillId, (short*)((char*)&skillId + 2), &itemSlot);   // 0x004c342a

    if (foundItem == 0)
        goto LAB_397e;

    if (g_pEQMain != 0)
        g_pEQMain->NeedsRedraw = 1;

    if (itemSlot != -1) {
        EQ_Container* container = (EQ_Container*)(Inventory[*(short*)((char*)&skillId + 2)]);
        if (container == 0)
            goto LAB_397e;
        if (container->Type != 1)
            goto LAB_397e;
        EQ_Item* item = container->items[itemSlot];
        if (item == 0)
            goto LAB_397e;
        if (IsStackable(item) != 0) {   // 0x004f0bd4
            EQ_Equipment* item2 = (EQ_Equipment*)(container->items[itemSlot]);
            messageData.to = -1;
            messageData.qty = -1;
            messageData.from = itemSlot + (*(short*)((char*)&skillId + 2) + 3) * 10;
            send_message((int)&g_world, OP_DeleteCharge, &messageData, sizeof(messageData), 1);   // 0x0054e51a
            unsigned char charges = item2->StackCount;
            if (charges <= 1) {
                ::operator delete((void *)((int)container->items[itemSlot]));  // 0x005c63b3
                container->items[itemSlot] = 0;
                goto LAB_397e;
            }
            item2->StackCount = charges - 1;
            goto LAB_397e;
        }
        ::operator delete((void *)((int)container->items[itemSlot]));  // 0x005c63b3
        container->items[itemSlot] = 0;
        messageData.to = -1;
        messageData.qty = 0;
        messageData.from = itemSlot + (*(short*)((char*)&skillId + 2) + 3) * 10;
        send_message((int)&g_world, OP_MoveItem, &messageData, sizeof(messageData), 1);   // 0x0054e51a
        goto LAB_397e;
    }

    {
        EQ_Item* item = Inventory[*(short*)((char*)&skillId + 2)];
        if (item == 0)
            goto LAB_397e;
        int stackable = IsStackable(item);   // 0x004f0bd4
        if (stackable != 0) {
            EQ_Equipment* itemB = (EQ_Equipment*)(Inventory[*(short*)((char*)&skillId + 2)]);
            messageData.to = -1;
            messageData.qty = -1;
            messageData.from = *(short*)((char*)&skillId + 2);
            send_message((int)&g_world, OP_DeleteCharge, &messageData, sizeof(messageData), 1);   // 0x0054e51a
            charges = itemB->StackCount;
            if (charges <= 1) {
                ::operator delete((void *)(Inventory[*(short*)((char*)&skillId + 2)]));  // 0x005c63b3
                Inventory[*(short*)((char*)&skillId + 2)] = 0;
                goto NZ_DISPATCH;
            }
            itemB->StackCount = charges - 1;
            goto LAB_397e;
        }
        {
            EQ_Equipment* itemB = (EQ_Equipment*)(Inventory[*(short*)((char*)&skillId + 2)]);
            if (itemB->Type != 1)
                goto LAB_3910;
            if (itemB != 0) {
                ((EQ_Container*)itemB)->~EQ_Container();   // ~EQ_Container 0x004cd789
                goto LAB_3910;
            }
            goto LAB_3917;
LAB_3910:
            ::operator delete((void *)((int)itemB));  // 0x005c63b3
LAB_3917:
            Inventory[*(short*)((char*)&skillId + 2)] = 0;
            InventoryItemId[*(short*)((char*)&skillId + 2)] = -1;
            messageData.to = -1;
            messageData.from = *(short*)((char*)&skillId + 2);
            messageData.qty = 0;
            send_message((int)&g_world, OP_MoveItem, &messageData, sizeof(messageData), 1);   // 0x0054e51a
            switch (*(short*)((char*)&skillId + 2)) {
            case SKILL_1H_BLUNT:
                g_pDisplay->CursorHasItem = 0;
                goto LAB_397e;
            case SKILL_2H_BLUNT:
                g_pDisplay->UpdateItemSlot(SpawnInfo, 0, (int)&g_0x005fba28); // 0x004a9e55
                goto LAB_397e;
            case SKILL_CHANNELING:
                g_pDisplay->UpdateItemSlot(SpawnInfo, 7, (int)&g_0x005fba28); // 0x004a9e55
                goto LAB_397e;
            case SKILL_CONJURATION:
                g_pDisplay->UpdateItemSlot(SpawnInfo, 8, (int)&g_0x005fba28); // 0x004a9e55
                goto LAB_397e;
            }
            goto LAB_397e;
        }
NZ_DISPATCH:
        switch (*(short*)((char*)&skillId + 2)) {
        case SKILL_1H_BLUNT:
            g_pDisplay->CursorHasItem = 0;
            goto LAB_397e;
        case SKILL_2H_BLUNT:
            g_pDisplay->UpdateItemSlot(SpawnInfo, 0, (int)&g_0x005fba28); // 0x004a9e55
            goto LAB_397e;
        case SKILL_CHANNELING:
            g_pDisplay->UpdateItemSlot(SpawnInfo, 7, (int)&g_0x005fba28); // 0x004a9e55
            break;
        case SKILL_CONJURATION:
            g_pDisplay->UpdateItemSlot(SpawnInfo, 8, (int)&g_0x005fba28); // 0x004a9e55
            break;
        }
        goto LAB_397e;
    }
LAB_397e:
    return foundItem;
}
