extern int g_0x0063beb0; // mode/state global (compared against 2)
// 0x004528d6 EQ_ItemData_Deactivate
// Member function, ECX=this, RET 0, void. 60 bytes.
// Slot 2 of the EQ_ItemData overlay vtable @ .rdata 0x005e77b8 -- the Deactivate slot
// (EQ_Guide_Deactivate 0x0044dcf9 / EQ_Overlay_Deactivate 0x0046a4f9 sit in the same slot).
// c2 renders a 16-bit -1 store as `or word ptr [ecx+off],0xffff` (8B) vs mov imm16 (9B).
// EDX = zero cache (4 uses: Active, Item, the byte cmp, and the sub-object store).

#include "EQ_Main.h"

#include "EQ_ItemData.h"
void EQ_ItemData::Deactivate()   // 0x004528d6
{
    InspectSlot = -1;
    Active = 0;
    Item = 0;
    if (g_0x0063beb0 == 2 && RedrawWinOnClose != 0) {
        InitializeOverlayProperties_t* p = &g_pEQMain->ItemDataWin;
        p->Changed = 1;
        p->Visible = 0;
    }
}
