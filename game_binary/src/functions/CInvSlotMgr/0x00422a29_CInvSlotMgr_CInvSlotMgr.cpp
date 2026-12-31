#include "CInvSlot.h"
#include "EQ_PC.h"

// 0x00422a29 CInvSlotMgr::CInvSlotMgr [SEH frame]



#include "CInvSlotMgr.h"

// 0x00422a29
CInvSlotMgr::CInvSlotMgr()
{
    NumInvSlots = 0;
    for (int i = 0; i < 450; ++i)
        InvSlots[i] = 0;

    CInvSlot* p = new CInvSlot;   // 0x00421b3e CInvSlot.h's CInvSlot() (was the stand-in ctor CInvSlot_l())
    p->Index = NumInvSlots;
    p->SetInvSlotWnd(0); // 0x00421b94

    EQ_PC* character = g_pCharInfo;
    if (character != 0) {
        int* item = ((int*)character->Inventory[0]);
        if (item != 0)
            p->SetItem(item); // 0x00421c22
    }

    InvSlots[NumInvSlots] = p;
    ++NumInvSlots;
}
