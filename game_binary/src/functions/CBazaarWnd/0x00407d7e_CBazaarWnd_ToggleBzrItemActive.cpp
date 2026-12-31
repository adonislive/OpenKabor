#include "CBazaarWnd.h"
#include "CInvSlotWnd.h"

// 0x00407d7e CBazaarWnd_ToggleBzrItemActive
// Mac, PPC and MMOBUGS's list have (int, bool); bool built 0 of 4: RebuildItemArray 0x00407293 passes the
// char field Entries[slot].Active, and the conversion to bool adds 5 bytes eqgame doesn't have, so the flag stays char.

#include "CChatManager.h"





#pragma optimize("y", off)
void CBazaarWnd::ToggleBzrItemActive(int itemId, char isActive)   // 0x00407d7e
{
    int inactiveText = g_pChatManager->GetRGBAFromIndex(12); // 0x0063d5d0; 0x004116b8
    int inactiveBg   = g_pChatManager->GetRGBAFromIndex(10); // 0x0063d5d0; 0x004116b8
    CInvSlotWnd** pSlot = BazaarSlot;   // left on purpose (measured): a walker beside the slot index; written BazaarSlot[slot] (or a second index) the code changes (201 -> 209 B)

    if (itemId == -1) {
        int slot = 0;
        int count = 80;
        do {
            if (Entries[slot].Active) {
                CInvSlotWnd* wnd = *pSlot;
                wnd->Tint = (int)0xff00df00;
                wnd->HoverTint = (int)0xff40ff40;
            } else {
                CInvSlotWnd* wnd = *pSlot;
                wnd->Tint = inactiveText;
                wnd->HoverTint = inactiveBg;
            }
            ++pSlot;
            ++slot;
            --count;
        } while (count != 0);
    } else {
        char isActiveLocal = isActive;
        int count = 80;
        int slot = 0;
        do {
            if (Entries[slot].ItemId == itemId) {
                Entries[slot].Active = isActiveLocal;
                CInvSlotWnd* wnd = *pSlot;
                if (isActiveLocal) {
                    wnd->Tint = (int)0xff00df00;
                    wnd->HoverTint = (int)0xff40ff40;
                } else {
                    wnd->Tint = inactiveText;
                    wnd->HoverTint = inactiveBg;
                }
            }
            ++pSlot;
            ++slot;
            --count;
        } while (count != 0);
    }
}
#pragma optimize("y", on)
