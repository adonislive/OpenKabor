
// 0x00428575 CMerchantWnd_ClearMerchantSlot


#include "CMerchantWnd.h"
void CMerchantWnd::ClearMerchantSlot(int slotIndex)   // 0x00428575
{
    if (slotIndex < 0 || slotIndex >= 0x50)
        return;
    EQ_Item** p = &Items[slotIndex];
    if (*p) {
        ::operator delete(*p);  // 0x005c63b3
        *p = 0;
    }
}
