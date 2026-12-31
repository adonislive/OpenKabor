#include "CInvSlotWnd.h"
#include "CXWnd.h"
#include "EQ_Equipment.h"
#include "EQ_Item.h"
extern const int g_0x005e5988[];  // .rdata table: the binary keeps it read-only, so const
#include "CInvSlot.h"
// 0x00421c22 CInvSlot::SetItem(EQ_Item*) attempt 6
// fix: StringTable as __thiscall member; SetTooltip in each branch (forces dup setup)

extern "C" int  g_0x0062ffe0;
#include "EQMisc.h"

#include "CXStr.h"

#include "StringTable.h"
#include "CTextureAnimation.h"





// 0x00421c22 CInvSlot::SetItem
void CInvSlot::SetItem(void* item)   // 0x00421c22
{
    int curCell = -1;
    CInvSlotWnd* wnd = InvSlotWnd;
    Item = (EQ_Item*)item;
    if (wnd) {
        if (((EQ_Equipment*)item)) {
            curCell = ((EQ_Equipment*)item)->IconID - 500;
            ((CTextureAnimation*)wnd->SubTexture)->SetCurCell(curCell); // 0x00596430
            EQ_Equipment* it = (EQ_Equipment*)Item;
            if (it->Type == 0) {
                int slots = 0;
                if (IsStackable((EQ_Item*)(int)it) != 0) {   // 0x004f0bd4
                    slots = (it->StackCount - 1) / (char)it->MaxCharges + 1;
                }
                InvSlotWnd->Quantity = slots;
            }
            ((CXWnd*)InvSlotWnd)->SetTooltip(Item->Name);
        } else {
            int code = wnd->EQType;
            if (code < 0x16) {
                ((CXWnd*)InvSlotWnd)->SetTooltip(g_pStringTable->getString(g_0x005e5988[code], 0)); // 0x007f9490; 0x00550efe
            } else {
                ((CXWnd*)InvSlotWnd)->SetTooltip((const char*)&g_0x0062ffe0);
            }
            InvSlotWnd->Quantity = 0;
            ((CTextureAnimation*)InvSlotWnd->SubTexture)->SetCurCell(-1); // 0x00596430
        }
    }
    if (TextureAnimation) {
        TextureAnimation->SetCurCell(curCell); // 0x00596430
    }
}
