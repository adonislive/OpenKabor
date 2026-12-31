// 0x004e7a18 msg_merchant_clearslot (PPC's name for this handler, msg_merchant_clearslot(_clearSlot*), the same record; ours was CMerchantWnd_ClearMerchantInventorySlot)

extern "C" unsigned char g_0x008092d8;
#include "EQ_Main.h"


#include "CMerchantWnd.h"
#include "Packets.h"   // clearSlot, message 0x4038
#include "EQMisc.h"   // g_bNewUI
// 0x004e7a18
void __cdecl msg_merchant_clearslot(clearSlot* msg)   // 0x004e7a18; message 0x4038
{
    if (g_bNewUI) {
        g_pMerchantWnd->ClearMerchantSlot((int)msg->slot);   // 0x0063d664; 0x00428575
    } else {
        if (!g_pEQMain)
            return;

        signed char slotByte = msg->slot;
        if (slotByte < 0)
            return;

        int slotIdx = (int)slotByte;
        EQ_Item* item = g_pEQMain->ItemList[slotIdx];
        if (!item)
            return;

        EQ_Item** ptrVal = g_pEQMain->SelectedItem;
        if (ptrVal && *ptrVal == item) {
            g_pEQMain->SelectedItem = 0;
            g_pEQMain->SelectedItemIndex = -1;
        }

        ::operator delete(g_pEQMain->ItemList[(int)msg->slot]);  // 0x005c63b3
        g_pEQMain->ItemList[(int)msg->slot] = 0;
        g_pEQMain->NeedsRedraw = 1;
    }
}
