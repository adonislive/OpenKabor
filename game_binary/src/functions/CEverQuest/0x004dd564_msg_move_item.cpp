#include "EQ_Bag.h"
#include "EQ_HSlider2.h"
#include "EQ_HSlider.h"
#include "CDisplay.h"
#include "EQ_Container.h"
#include "EQ_Item.h"
#include "EQ_PC.h"
#include "EQ_Equipment.h"
// 0x004dd564 msg_move_item — attempt 1
// __cdecl int msg_move_item(int sourceSlotId, int destSlotId, int param3)

extern "C" unsigned char g_0x008092d8;   // is_new_ui
class CContainerMgr;
extern "C" CContainerMgr* g_0x0063d6b8;   // the container manager
#include "EQ_Main.h"

#include "EQMisc.h"
int __cdecl MoveItemQty(EQ_Equipment** ppSource, EQ_Equipment** ppDest, char qty, short*, void*);   // definer's C++ declaration; 0x004f09dd

#include "CXWnd.h"

struct BagSub { int bag; int sub; };


static __inline BagSub unpackSlot(int packed)
{
    BagSub bs;
    bs.bag = packed / 10;
    bs.sub = packed % 10;
    return bs;
}

#include "CContainerMgr.h"

int __cdecl msg_move_item(int sourceSlotId, int destSlotId, int param3)   // 0x004dd564
{
    EQ_Item* sourceItem = 0;
    EQ_Item* destItem = 0;
    EQ_Item** sourceSlotPtr;
    EQ_Item** destSlotPtr;
    if (sourceSlotId < 0x1e) {
        if (g_pCharInfo->Inventory[sourceSlotId] != 0)
            sourceSlotPtr = &g_pCharInfo->Inventory[sourceSlotId];
        else
            return 0;
    } else {
        BagSub bs = unpackSlot(sourceSlotId - 0x1e);
        EQ_Item* p = g_pCharInfo->Inventory[bs.bag];
        if (p == 0) return 0;
        if (p->Type != 1) return 0;
        if (((EQ_Container*)p)->items[bs.sub] != 0)
            sourceSlotPtr = &((EQ_Container*)p)->items[bs.sub];
        else
            return 0;
    }

    if (destSlotId == -1) {
        if (g_bNewUI != 0) {
            if ((char)((EQ_Item*)*sourceSlotPtr)->Type == 1) {
                g_pContainerMgr->CloseContainer((EQ_Container*)*sourceSlotPtr, 1);   // 0x0063d6b8; 0x004169e5
            }
        } else {
            if (g_pHSlider2 != 0 && g_pHSlider2->Active != 0)
                g_pHSlider2->Deactivate();
            if (g_pHSlider != 0 && g_pHSlider->Active != 0) {
                g_pHSlider->Cancelled = 1;
                g_pHSlider->Deactivate();
            }
            if (g_pBag2->Active != 0 && (int)g_pBag2->Container == (int)*sourceSlotPtr) {
                (g_pBag2->Container)->isOpen = 0;
                g_pBag2->Deactivate();
                g_pBag2->Container = 0;
            }
            if (g_pBag1->Active != 0 && (int)g_pBag1->Container == (int)*sourceSlotPtr) {
                (g_pBag1->Container)->isOpen = 0;
                g_pBag1->Deactivate();
                g_pBag1->Container = 0;
            }
        }
        ::operator delete((void*)*sourceSlotPtr);  // 0x005c63b3
        *sourceSlotPtr = 0;
        if (sourceSlotId != 0) return 1;
        g_pDisplay->CursorHasItem = 0;
        if (g_pEQMain == 0) return 1;
        g_pEQMain->CursorObject = 0;
        return 1;
    }

    if (destSlotId < 0x1e) {
        destSlotPtr = &g_pCharInfo->Inventory[destSlotId];
    } else {
        EQ_Item* p = g_pCharInfo->Inventory[((destSlotId - 0x1e) / 10)];
        if (p == 0) return 0;
        if (p->Type != 1) return 0;
        destSlotPtr = &((EQ_Container*)p)->items[(destSlotId - 0x1e) % 10];
    }
    if (sourceSlotPtr == 0) return 0;
    if (destSlotPtr == 0) return 0;

    sourceItem = (EQ_Item*)*sourceSlotPtr;
    destItem = (EQ_Item*)*destSlotPtr;
    if (sourceItem == 0) {
        if (destItem != 0) goto swapA;
        return 0;
    } else {
        if (destItem == 0) goto swapA;
        if (IsStackable(sourceItem) == 0 || sourceItem->ID != destItem->ID) goto swapB;   // 0x004f0bd4
        if (MoveItemQty((EQ_Equipment** )(&sourceItem), (EQ_Equipment** )(&destItem), param3, 0, 0) != 0) goto writeback;   // 0x004f09dd
        return 0;
    }
swapA:
    {
        EQ_Item* t = sourceItem;
        sourceItem = destItem;
        destItem = t;
        goto writeback;
    }
swapB:
    {
        EQ_Item* t = sourceItem;
        sourceItem = destItem;
        destItem = t;
    }
writeback:
    *sourceSlotPtr = sourceItem;
    *destSlotPtr = destItem;
    if (g_pCharInfo->Inventory[0] != 0)
        g_pDisplay->CursorHasItem = 1;
    else
        g_pDisplay->CursorHasItem = 0;
    return 1;
}
