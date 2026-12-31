#include "CInvSlotWnd.h"

// 0x00423010 CInvSlotMgr_FindInvSlot




#include "CInvSlotMgr.h"
#include "CInvSlot.h"
void* CInvSlotMgr::FindInvSlot(int slotId)   // 0x00423010
{
    for (int i = 0; i < NumInvSlots; i++) {
        if (InvSlots[i] != 0) {
            CInvSlotWnd* pWnd = InvSlots[i]->InvSlotWnd;
            int id = -1;
            if (pWnd != 0) {
                id = pWnd->EQType;
            }
            if (id == slotId) {
                return InvSlots[i];
            }
        }
    }
    return 0;
}
