#include "CInvSlot.h"

// 0x005a7700 CInvSlotWnd::~CInvSlotWnd (Mac, MMOBUGS EQClasses.h:2497): deletes its font (the font's deleting destructor, vtable slot 0) and, unless it
// is a hot-button slot, detaches its CInvSlot (CInvSlot::SetInvSlotWnd 0x00421b94 with 0)


struct ReleasePtr_iswd {
    virtual void Release(int);
};




#include "CInvSlotWnd.h"
typedef char CInvSlotWnd_size_check[sizeof(CInvSlotWnd) == 0x12C ? 1 : -1];

#pragma optimize("t", on)

CInvSlotWnd::~CInvSlotWnd()   // 0x005a7700
{
    ReleasePtr_iswd* p = (ReleasePtr_iswd*)Font;
    if (p) {
        p->Release(1);
        Font = 0;
    }
    if (HotButtonSlot == 0) {
        CInvSlot* slot = InvSlot;
        if (slot) {
            slot->SetInvSlotWnd(0); // 0x00421b94
        }
    }
}
#pragma optimize("", on)
