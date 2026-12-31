
// 0x004398b9 CTradeWnd_TradeItemChanged
// thiscall, 2 stack args (RET 8). ECX=this->ESI. EBP frame.
// Calls IsMyTradeSlot 0x00439872 as thiscall member, checks results


#include "CTradeWnd.h"
void CTradeWnd::TradeItemChanged(int slotId1, int slotId2)   // 0x004398b9
{
    bool outBool1;
    bool result1 = IsMyTradeSlot(slotId1, &outBool1);   // 0x00439872
    bool outBool2;
    bool result2 = IsMyTradeSlot(slotId2, &outBool2);   // 0x00439872
    if (result1 + result2 != 0) {
        SetHisReadyTrade(0); // 0x00439f24
    } else if (outBool2 + outBool1 != 0) {
        SetHisReadyTrade(0); // 0x00439f24
    }
}
