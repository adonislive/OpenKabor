#include "CInvSlot.h"
// 0x00422f42 CInvSlotMgr::CreateInvSlot
// Named walker q DEFINED INSIDE the loop (-> IV init lands in the preheader, no LEA hoist)
// + one found-path use of (*q) to win the q-vs-nSlots rank.
// Queue [q, nSlots, p] tick 0 == original: i=EAX, q=ECX, nSlots=EDX, slot=EDI. Loop byte-exact.
// Residual 3B: q still live at the found path, so the element temp takes EDX not ECX
// (+0x55, +0x60) and the call's this reloads via q (+0x63 mov ecx,[ecx] vs mov ecx,[esi]).
extern "C" inline int __cdecl EQTRACE(...) { return 0; }   // 0x00402314; -- own pick-any copy

struct CInvSlotWnd;



#include "CInvSlotMgr.h"
void* CInvSlotMgr::CreateInvSlot(void* pWnd)   // 0x00422f42
{
    int i = 0;
    CInvSlot** q;
    goto scan;
found:
    InvSlots[i]->Index = i;
    InvSlots[i]->SetInvSlotWnd(((CInvSlotWnd*)pWnd)); // 0x00421b94
    InvSlots[i]->SetItem(0); // 0x00421c22
    return InvSlots[i];
scan:
    if (NumInvSlots > 0) {
        for (; q = &InvSlots[i], i < NumInvSlots; i++) {
            if ((*q)->InvSlotWnd == 0) goto found;
        }
    }
    if (NumInvSlots < 0x1c2) {
        CInvSlot* newSlot = new CInvSlot;   /* 0x00421b3e CInvSlot.h ctor */
        newSlot->Index = NumInvSlots;
        newSlot->SetInvSlotWnd(((CInvSlotWnd*)pWnd)); // 0x00421b94
        newSlot->SetItem(0); // 0x00421c22
        InvSlots[NumInvSlots] = newSlot;
        NumInvSlots++;
        return newSlot;
    }
    EQTRACE((int)"Exceeded max number of Inventory Slots. Max %d. Tried to add number %d.\n",0x1c2, NumInvSlots);   // 0x00402314; 0x005fd390
    return 0;
}
