#include "CDisplay.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "CConfirmationDialog.h"
#include "EQ_Item.h"
#include "EQ_Container.h"
#include "CLootWnd.h"
#include "CTradeWnd.h"
// 0x00422b1c CInvSlotMgr_MoveItem  [RET 0x10, 4 params]
// Zeal calls this address through a helper of its own, move_item (game_functions.cpp:223-224), not a name for the member.
// LAB_c13 written in the ORIGINAL block order/polarity so 0x7ee is used 3x
// (orig: mov edx,0x7ee ; cmp eax,edx ; cmp eax,edx ; lea edi,[eax-0x7ee])

#pragma optimize("y", off)


#include "EQ_PC.h"






class CConfirmationDialog;
#include "CContainerMgr.h"
extern "C" CContainerMgr* g_0x0063d6b8;   // the container manager
extern "C" int           g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays); World (passed by address)

extern "C" int  __cdecl CanGoInBag(EQ_Item*, EQ_Container*, int);      // 0x004f11a3; CanGoInBag
#include "EQMisc.h"
extern "C" int  __cdecl send_message(void*, int, void*, int, int);  // 0x0054e51a; send_message/OpCode

struct LOCALS {
    EQ_Container* l14;   // deepest slot
    EQ_Container* l10;
};

#include "CInvSlotMgr.h"

int CInvSlotMgr::MoveItem(unsigned int fromSlot, register int toSlot, int showErrorMessage, int allowCombine)   // 0x00422b1c
{
    EQ_Item* item;
    int slotOffset;
    EQ_Container* container;
    EQ_Item** sourceItemPtrPtr;
    EQ_Item** destItemPtr;
    LOCALS lo;
    moveItem moveMsg;   // message 0x412C: the item move just made
    char tradeSlotInvolved;
    EQ_PC* pChar;

    tradeSlotInvolved = 0;
    if (toSlot >= 5000 && toSlot < 0x13a6) {
LAB_end:
        return 0;
    }
    if ((int)fromSlot >= 8000 && (int)fromSlot < 0x1f5e) return 0;
    if (toSlot >= 8000 && toSlot < 0x1f5e) return 0;

    sourceItemPtrPtr = 0;
    destItemPtr = 0;
    lo.l14 = 0;
    lo.l10 = 0;

    {
        CConfirmationDialog* pDlg = g_pConfirmationDialog;   // 0x0063d5d4
        if (pDlg->Activated != 0 &&
            (pDlg->Category == 5 || pDlg->Category == 0x15)) {
            pDlg->Deactivate();
        }
    }

    // ---- SOURCE dispatch (fromSlot) ----
    pChar = g_pCharInfo;
    if ((int)fromSlot >= 0) {
        if ((int)fromSlot >= 0x1e) goto LAB_bc3;
        sourceItemPtrPtr = &pChar->Inventory[fromSlot];
        goto LAB_cd0;
LAB_ca6:
        return 1;
    }
    if ((int)fromSlot < 0x1e) goto LAB_c13;
LAB_bc3:
    if ((int)fromSlot <= 0x14a) {
        slotOffset = fromSlot - 0x1e;
        if (pChar->Inventory[slotOffset / 10] == 0) return 0;
        if (((EQ_Container*)pChar->Inventory[slotOffset / 10])->Type != 1) return 0;
        lo.l14 = (EQ_Container*)pChar->Inventory[slotOffset / 10];
        sourceItemPtrPtr = &lo.l14->items[slotOffset % 10];
        goto LAB_cd0;
    }
LAB_c13:
    if ((int)fromSlot >= 2000) {
        if ((int)fromSlot >= 0x7ee) goto LAB_c2b;
        sourceItemPtrPtr = &pChar->InventoryBankItem[fromSlot - 2000];
        goto LAB_cd0;
    }
    if ((int)fromSlot < 0x7ee) goto LAB_c4c;
LAB_c2b:
    if ((int)fromSlot <= 0x91a) {
        slotOffset = fromSlot - 0x7ee;
        if (pChar->InventoryBankItem[slotOffset / 10] == 0) return 0;
        if ((((EQ_Container*)pChar->InventoryBankItem[slotOffset / 10]))->Type != 1) return 0;
        lo.l14 = ((EQ_Container*)pChar->InventoryBankItem[slotOffset / 10]);
        sourceItemPtrPtr = &lo.l14->items[slotOffset % 10];
        goto LAB_cd0;
    }
LAB_c4c:
    if ((int)fromSlot < 4000 || 0x10ea < (int)fromSlot) {
    if ((int)fromSlot >= 5000 && (int)fromSlot < 0x13a6) {
        g_pLootWnd->RequestLootSlot(fromSlot - 5000, 0); // 0x00426b02
        return 1;
    }
    }
    else {
        lo.l14 = g_pContainerMgr->WorldContainer;   // 0x0063d6b8
        sourceItemPtrPtr = &lo.l14->items[(int)(fromSlot - 4000) % 10];
        goto LAB_cd0;
    }

    while (1) {
    if ((int)fromSlot >= 3000) {
        if ((int)fromSlot >= 0xbd6) goto LAB_c8f;
        break;
    }
    if ((int)fromSlot < 0xbd6) goto LAB_cd0;
LAB_c8f:
    if ((int)fromSlot <= 0xd02) goto LAB_end;

LAB_cd0:
    pChar = g_pCharInfo;
    // ---- DEST dispatch (toSlot) ----
    if (toSlot < 0x1e) {
        destItemPtr = &pChar->Inventory[toSlot];
        goto LAB_e0b;
    }
    else if (toSlot <= 0x14a) {
        slotOffset = toSlot - 0x1e;
        container = (EQ_Container*)pChar->Inventory[slotOffset / 10];
        if (container == 0) goto LAB_end;
        if (container->Type != 1) goto LAB_end;
        lo.l10 = container;
        destItemPtr = &container->items[slotOffset % 10];
    }
    else {
        if (toSlot >= 2000) {
            if (toSlot < 0x7ee) {
                destItemPtr = &pChar->InventoryBankItem[toSlot - 2000];
                goto LAB_e0b;
            }
LAB_d46:
            if (toSlot <= 0x91a) {
                slotOffset = toSlot - 0x7ee;
                container = ((EQ_Container*)pChar->InventoryBankItem[slotOffset / 10]);
                if (container == 0) goto LAB_end;
                if (container->Type != 1) goto LAB_end;
                lo.l10 = container;
                destItemPtr = &container->items[slotOffset % 10];
                goto LAB_e0b;
            }
        }
        else {
            if (toSlot >= 0x7ee) goto LAB_d46;
        }
        if (toSlot < 4000 || 0x10ea < toSlot) {
        if (toSlot >= 3000) {
            if (toSlot < 0xbc0) {
                destItemPtr = &g_pTradeWnd->TradeArray[toSlot - 0xbb8];
            }
            else {
                if (toSlot < 0xbd6 || 0xd02 < toSlot) goto LAB_e0b;
                slotOffset = toSlot - 0xbd6;
                if (((EQ_Container*)g_pTradeWnd->TradeArray[slotOffset / 10]) == 0) goto LAB_end;
                if (((EQ_Container*)g_pTradeWnd->TradeArray[slotOffset / 10])->Type != 1) goto LAB_end;
                lo.l10 = ((EQ_Container*)g_pTradeWnd->TradeArray[slotOffset / 10]);
                destItemPtr = &lo.l10->items[slotOffset % 10];
            }
        }
        else {
            if (toSlot < 0xbd6 || 0xd02 < toSlot) goto LAB_e0b;
            slotOffset = toSlot - 0xbd6;
            if (((EQ_Container*)g_pTradeWnd->TradeArray[slotOffset / 10]) == 0) goto LAB_end;
            if (((EQ_Container*)g_pTradeWnd->TradeArray[slotOffset / 10])->Type != 1) goto LAB_end;
            lo.l10 = ((EQ_Container*)g_pTradeWnd->TradeArray[slotOffset / 10]);
            destItemPtr = &lo.l10->items[slotOffset % 10];
        }
        tradeSlotInvolved = 1;
        }
        else {
            lo.l10 = g_pContainerMgr->WorldContainer;   // 0x0063d6b8
            destItemPtr = &lo.l10->items[(toSlot - 4000) % 10];
        }
    }

LAB_e0b:
    if (sourceItemPtrPtr == 0) goto LAB_end;
    if (destItemPtr == 0) goto LAB_end;
    item = *sourceItemPtrPtr;
    if (item == 0 && *destItemPtr == 0) goto LAB_end;
    if (lo.l14 != 0) {
        if (lo.l10 != 0) goto LAB_end;
        item = *destItemPtr;
        if (item != 0 && CanGoInBag(item, lo.l14, showErrorMessage) == 0) goto LAB_end;   // 0x004f11a3
    }
    else {
        if (lo.l10 == 0) goto LAB_e67;
        if (item != 0 && CanGoInBag(item, lo.l10, showErrorMessage) == 0) goto LAB_end;   // 0x004f11a3
    }

LAB_e67:
    if (allowCombine == 0 ||
        SwapCombine((EQ_Item**)((int*)(sourceItemPtrPtr)), (EQ_Item**)((int*)(destItemPtr)), (short)fromSlot, (short)toSlot) == 0) {
        if (*sourceItemPtrPtr != 0 && *destItemPtr != 0 &&
            IsStackable(*sourceItemPtrPtr) != 0 &&   // 0x004f0bd4
            (*sourceItemPtrPtr)->ID == (*destItemPtr)->ID) {
            goto LAB_end;
        }
        item = *sourceItemPtrPtr;
        *sourceItemPtrPtr = *destItemPtr;
        *destItemPtr = item;
        moveMsg.qty = 0;
        moveMsg.from = fromSlot;
        moveMsg.to = toSlot;
        send_message(&g_world, OP_MoveItem, &moveMsg, sizeof(moveMsg), 1);   // 0x0054e51a
        if (tradeSlotInvolved != 0) {
            g_pTradeWnd->TradeItemChanged(fromSlot, toSlot); // 0x004398b9
        }
        if (fromSlot == 0 || toSlot == 0) {
            if (g_pCharInfo->Inventory[0] != 0)
                g_pDisplay->CursorHasItem = 1;
            else
                g_pDisplay->CursorHasItem = 0;
        }
        goto LAB_ca6;
    }
    else if (tradeSlotInvolved != 0) {
        g_pTradeWnd->TradeItemChanged(fromSlot, toSlot); // 0x004398b9
        goto LAB_ca6;
    }
    goto LAB_ca6;
    }
    return 0;
}
