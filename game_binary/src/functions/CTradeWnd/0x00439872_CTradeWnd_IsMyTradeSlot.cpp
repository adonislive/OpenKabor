// 0x00439872 CTradeWnd_IsMyTradeSlot
// MMOBUGS's list's name only (EQClasses.h:4614, bool IsMyTradeSlot(int, bool*); EQClasses.cpp:2879); Mac and PPC have
// no such name. Ours: IsTradeSlot. It returns 1 when the slot id is one of my trade slots, and sets *outBool when it
// is a trade slot that is not mine. Caller: TradeItemChanged 0x004398b9 (twice).
// Minimal kept back-edge: do{...}while(slotId==0). At the bottom slotId is in
// [0xBB8,0xD02] so the condition is always false (runs once) but c2 can't fold
// it -> keeps a cheap `test ecx; jz top` back-edge that sinks true. No counter.

#include "CTradeWnd.h"
bool CTradeWnd::IsMyTradeSlot(int slotId, bool* outBool)   // 0x00439872
{
    if (outBool)
        *outBool = 0;

    do {
        if (slotId < 0xBB8) break;
        if (slotId > 0xD02) break;
        if ((slotId < 0xBC0 || slotId >= 0xBC8) && slotId <= 0xC26)
            return 1;
        if (outBool) *outBool = 1;
    } while (slotId == 0);

    return 0;
}
