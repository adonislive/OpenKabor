#include "CSliderWnd.h"

// 0x0042f65a CQuantityWnd_Accept
// MMOBUGS's list, where the line is commented out and has no parameter list (EQClasses.h:3753, private part); not in
// EQClasses.cpp; Mac and PPC have no such name.
// Zeal hooks this address as "QtyPickupItem" (npc_give.cpp:252), and Zeal ranks first in our source order; the name is
// Accept all the same. Zeal's other hooks in that file carry the game function's class and name
// ("CEverquestMoveMoney" 0x00530fd3, "CInvSlotMgrMoveItem" 0x00422b1c), while "QtyPickupItem" names Zeal's own use, a
// split stack picked up (npc_give.cpp:13-16). Our callers open this window for buying, selling, bank and inventory
// money, item stacks and a window's alpha, and this function accepts the quantity for all of them, so Zeal's name says
// less than the function does. Ours: GetValue, though it
// returns nothing; the old label named CSliderWnd. It stores the slider's value in Quantity, closes the window
// (Deactivate 0x00419e3c), sends the value to CallerWnd as notification 0x1d, and clears CallerWnd.
// Callers: WndNotification 0x0042f41d (the Accept button, and the edit box), Activate 0x0042f28a.
// ECX = this. No stack args. RET (plain).
// PUSH ESI / MOV ESI, ECX  -- save this in ESI
// PUSH EDI
// MOV ECX, [ESI+0x144]  -- load curValue into ECX (as this for CSliderWnd::GetValue 0x005a6d80)
// LEA EDI, [ESI+0x138]  -- EDI = &thumbValue
// CALL CSliderWnd::GetValue 0x005a6d80  -- returns int in EAX
// MOV [EDI], EAX  -- store to thumbValue
// MOV EAX, [ESI]  -- vtable
// MOV ECX, ESI    -- this
// CALL [EAX+0x88] -- vtable call (index 34)
// MOV ECX, [ESI+0x140]  -- load notifyWnd
// TEST ECX, ECX / JZ done
// MOV EAX, [ECX]  -- notifyWnd's vtable
// PUSH EDI  -- push &thumbValue
// PUSH 0x1d  -- push 29
// PUSH ESI  -- push this
// CALL [EAX+0x84]  -- notifyWnd->WndNotification(this, 0x1d, &thumbValue)
// AND [ESI+0x140], 0  -- notifyWnd = NULL
// done: POP EDI / POP ESI / RET


// vtable offset 0x88 = index 34

// vtable offset 0x84 = index 33


#include "CQuantityWnd.h"
void CQuantityWnd::Accept()   // 0x0042f65a
{
    Quantity = Slider->GetValue(); // 0x005a6d80
    Deactivate();
    if (CallerWnd != 0) {
        CallerWnd->WndNotification(this, 0x1d, &Quantity);
        CallerWnd = 0;
    }
}
