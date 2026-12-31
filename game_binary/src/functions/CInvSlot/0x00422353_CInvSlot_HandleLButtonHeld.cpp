#include "CCursorAttachment.h"
#include "EQ_Item.h"
#include "EQ_Equipment.h"
// 0x00422353 CInvSlot_HandleLButtonHeld

#include "EQMisc.h"


#include "CInvSlot.h"
#include "CInvSlotWnd.h"
void CInvSlot::HandleLButtonHeld(int, int)   // 0x00422353
{
    CInvSlotWnd* wnd = InvSlotWnd;
    if (!wnd) return;

    int index = wnd->EQType;
    CTextureAnimation* background = wnd->Background;

    if (index == -1) return;
    if (index >= 0x1E) return;

    if (!g_pCursorAttachment->IsOkToActivate(8)) return; // 0x00419444

    int quantity = -1;
    if (Item) {
        if (IsStackable(Item)) {   // 0x004f0bd4
            EQ_Equipment* it = (EQ_Equipment*)Item;
            quantity = (((unsigned char)it->StackCount - 1) / (signed char)(char)it->MaxCharges) + 1;
        }
    }

    g_pCursorAttachment->Activate(background, 8, index, quantity);   // 0x0063d640; 0x00418abb
}
