
// 0x00422ade CInvSlotMgr::~CInvSlotMgr
// Destructor: loops InvSlots[], deletes non-null, zeros count


#include "CInvSlotMgr.h"
#include "CInvSlot.h"

// 0x00422ade
CInvSlotMgr::~CInvSlotMgr()
{
    for (int i = 0; i < NumInvSlots; i++) {
        if (InvSlots[i]) {
            delete InvSlots[i];
            InvSlots[i] = 0;
        }
    }
    NumInvSlots = 0;
}
