#include "EQPlayer.h"
#include "CMerchantWnd.h"
#include "CInvSlotMgr.h"
#include "CInvSlotWnd.h"
#include "CInvSlot.h"
#include "CTextureAnimation.h"
#include "CDisplay.h"

// 0x004271bf CMerchantWnd::OnProcessFrame (218 bytes)

#define VF virtual void
#undef VF






#pragma optimize("y", off)
int CMerchantWnd::OnProcessFrame()   // 0x004271bf
{
    if (Activated) {
        unsigned int* pNext = &NextCheckTime;
        unsigned int timer = g_pDisplay->GameTimeMs;
        if (timer >= *pNext) {
            *pNext = timer + 500;
            EQPlayer* merchant = g_pMerchant;
            if (merchant) {
                float dist = g_pDisplay->PlayerDistance(merchant, g_pSelf, 0.0f);
                if (dist > 20.0f) {   // 0x005e3840
                    Deactivate();
                } else if (InventoryItemSlot == -1 && Items[0] != 0) {
                    CInvSlotWnd* pIface = MerchantSlot[0];
                    if (pIface) {
                        CInvSlot** slotAddr = &pIface->InvSlot;
                        CInvSlot* slot = *slotAddr;
                        if (slot->TextureAnimation->GridCell > -1) {
                            InventoryItemSlot = 0x1770;
                            g_pInvSlotMgr->SelectSlot(*slotAddr); // 0x0063d6b4; 0x00423054
                            SelectBuySellSlot(InventoryItemSlot, MerchantSlot[0]->InvSlot->TextureAnimation); // 0x00427614
                        }
                    }
                }
            }
        }
    }
    return CXWnd::OnProcessFrame();   // 0x00573490
}
#pragma optimize("", on)
