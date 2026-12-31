#include "EQ_Requestor.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQ_Container.h"
#include "EQ_Item.h"
// 0x0047db86 EQ_Main_MoveItem
#include "EQ_Main.h"


#include "EQ_PC.h"
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

extern "C" int  CanGoInBag(EQ_Item* item, EQ_Item* container, int checkBag);   // 0x004f11a3
#include "EQMisc.h"
extern "C" int  send_message(void* world, int op, void* msg, int len, int flag);   // 0x0054e51a


int EQ_Main::MoveItem(int sourceSlotId, int destSlotId, int checkBagCompatibility, int checkCombine)   // 0x0047db86
{
    struct FR { EQ_Item* sourceContainer; EQ_Item** sourceItemPtr; EQ_Item* destContainer; };
    FR fr;
    EQ_Item** destItemPtr;
    moveItem msgBuf;   // message 0x412C: the item move just made (Packets.h, through EQ_Requestor.h)
    int   off;
    EQ_Item* movedItem;
    EQ_Item* dc;

    destItemPtr = 0;
    fr.sourceItemPtr = 0;
    fr.sourceContainer = 0;
    fr.destContainer = 0;

    if (g_pRequestor != 0 && g_pRequestor->Active != 0 &&
        (g_pRequestor->RequestType == 5 || g_pRequestor->RequestType == 0x15)) {
        g_pRequestor->Deactivate(1);
    }


    while (1) {
    if (sourceSlotId >= 0 && sourceSlotId < 30) {
        fr.sourceItemPtr = &g_pCharInfo->Inventory[sourceSlotId];
    }
    else if (sourceSlotId >= 30 && sourceSlotId <= 330) {
        { EQ_Item* bag = g_pCharInfo->Inventory[(sourceSlotId - 30) / 10];
        if (bag == 0) goto LAB_fail;
        if (bag->Type != 1) goto LAB_fail;
        fr.sourceContainer = bag; }
        off = sourceSlotId - 30;
        goto SRC_MOD;
    }
    else if (sourceSlotId >= 2000 && sourceSlotId < 2030) {
        fr.sourceItemPtr = &g_pCharInfo->InventoryBankItem[sourceSlotId - 2000];
    }
    else if (sourceSlotId >= 2030 && sourceSlotId <= 2330) {
        { EQ_Item* bag = g_pCharInfo->InventoryBankItem[(sourceSlotId - 2030) / 10];
        if (bag == 0) goto LAB_fail;
        if (bag->Type != 1) goto LAB_fail;
        fr.sourceContainer = bag; }
        off = sourceSlotId - 2030;
        goto SRC_MOD;
    }
    else if (sourceSlotId >= 3000 && sourceSlotId < 3030) {
        fr.sourceItemPtr = &g_pEQMain->TradeMyItems[sourceSlotId - 3000];
    }
    else if (sourceSlotId >= 3030 && sourceSlotId <= 3330) {
        { EQ_Item* bag = g_pEQMain->TradeMyItems[(sourceSlotId - 3030) / 10];
        if (bag == 0) goto LAB_fail;
        if (bag->Type != 1) goto LAB_fail;
        fr.sourceContainer = bag; }
        off = sourceSlotId - 3030;
        goto SRC_MOD;
    }
    else if (sourceSlotId >= 4000 && sourceSlotId <= 4330) {
        fr.sourceContainer = (EQ_Item*)g_pEQMain->WorldContainer;
        off = sourceSlotId - 4000;
SRC_MOD:
        fr.sourceItemPtr = &((EQ_Container*)fr.sourceContainer)->items[off % 10];
    }

    if (destSlotId < 30) {
        destItemPtr = &g_pCharInfo->Inventory[destSlotId];
    }
    else if (destSlotId <= 330) {
        { int i2 = (destSlotId - 30) / 10;
        if (g_pCharInfo->Inventory[i2] == 0) goto LAB_fail;
        if ((char)(g_pCharInfo->Inventory[i2])->Type != 1) goto LAB_fail;
        dc = g_pCharInfo->Inventory[i2]; }
        fr.destContainer = dc;
        destItemPtr = &((EQ_Container*)dc)->items[(destSlotId - 30) % 10];
    }
    else {
        if (destSlotId >= 2000 && destSlotId < 2030) {
            destItemPtr = &g_pCharInfo->InventoryBankItem[destSlotId - 2000];
        }
        else if (destSlotId >= 2030 && destSlotId <= 2330) {
            { int i4 = (destSlotId - 2030) / 10;
            if (g_pCharInfo->InventoryBankItem[i4] == 0) goto LAB_fail;
            if ((char)(g_pCharInfo->InventoryBankItem[i4])->Type != 1) goto LAB_fail;
            dc = g_pCharInfo->InventoryBankItem[i4]; }
            off = destSlotId - 2030; fr.destContainer = dc;
            goto DST_MOD;
        }
        else if (destSlotId >= 3000 && destSlotId < 3030) {
            destItemPtr = &g_pEQMain->TradeMyItems[destSlotId - 3000];
        }
        else if (destSlotId >= 3030 && destSlotId <= 3330) {
            { int i6 = (destSlotId - 3030) / 10;
            if (g_pEQMain->TradeMyItems[i6] == 0) goto LAB_fail;
            if ((char)g_pEQMain->TradeMyItems[i6]->Type != 1) goto LAB_fail;
            dc = g_pEQMain->TradeMyItems[i6]; }
            fr.destContainer = dc; off = destSlotId - 3030;
DST_MOD:
            destItemPtr = &((EQ_Container*)dc)->items[off % 10];
        }
        else if (destSlotId >= 4000 && destSlotId <= 4330) {
            { EQ_Item* cb = (EQ_Item*)g_pEQMain->WorldContainer;
            fr.destContainer = cb;
            destItemPtr = &((EQ_Container*)cb)->items[(destSlotId - 4000) % 10]; }
        }
    }

    if (fr.sourceItemPtr == 0) goto LAB_fail;
    if (destItemPtr == 0) goto LAB_fail;
    movedItem = *fr.sourceItemPtr;
    if (movedItem == 0 && *destItemPtr == 0) goto LAB_fail;

    if (fr.sourceContainer != 0) {
        if (fr.destContainer != 0) goto LAB_fail;
        movedItem = *destItemPtr;
        if (movedItem != 0 && CanGoInBag(movedItem, fr.sourceContainer, checkBagCompatibility) == 0)   // 0x004f11a3
            goto LAB_fail;
    }
    else {
        if (fr.destContainer != 0 && movedItem != 0 &&
            CanGoInBag(movedItem, fr.destContainer, checkBagCompatibility) == 0)   // 0x004f11a3
            goto LAB_fail;
    }
LAB_debd:

    if (checkCombine != 0 &&
        SwapCombine((EQ_Item**)((int*)(fr.sourceItemPtr)), (EQ_Item**)((int*)(destItemPtr)), (short)(sourceSlotId), (short)(destSlotId)) != 0)
        goto LAB_ok;

    if (*fr.sourceItemPtr != 0 && *destItemPtr != 0 &&
        IsStackable(*fr.sourceItemPtr) != 0 &&   // 0x004f0bd4
        (*fr.sourceItemPtr)->ID == (*destItemPtr)->ID)
        goto LAB_fail;
    movedItem = *fr.sourceItemPtr;
    *fr.sourceItemPtr = *destItemPtr;
    *destItemPtr = movedItem;
    msgBuf.qty = 0;
    msgBuf.from = sourceSlotId;
    msgBuf.to = destSlotId;
    send_message(&g_world, OP_MoveItem, &msgBuf, sizeof(msgBuf), 1);   // 0x0054e51a
    return 1;
    }
LAB_fail:
    return 0;
LAB_ok:
    return 1;
}
