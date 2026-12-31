#include "CItemDisplayWnd.h"
#include "CSpellBookWnd.h"
#include "EQ_PC.h"

// 0x0043525a CSpellBookWnd_DisplaySpellInfo
// MMOBUGS's list (EQClasses.h:4167, void DisplaySpellInfo(int); EQClasses.cpp:2726, right after
// HandleSpellInfoDisplay, its name for our 0x00435234) and Mac (__ZN13CSpellBookWnd16DisplaySpellInfoEi); Zeal names
// nothing here. Ours: DisplaySpellDetails. The by-slot overload of DisplaySpellInfo(CXWnd*) 0x00435234: for that
// slot's spell it toggles the item display window to show it. Caller: DisplaySpellInfo(CXWnd*) 0x00435234.
extern "C" bool __cdecl IsValidSpellIndex(int);  // 0x004d79ea; IsValidSpellIndex




void CSpellBookWnd::DisplaySpellInfo(int spellSlotIndex)   // 0x0043525a
{
    int globalIndex = spellSlotIndex + SpellBookIndex * 8;
    if (globalIndex < 0x100) {
        if (IsValidSpellIndex((int)(short)g_pCharInfo->SpellBook[globalIndex])) {   // 0x004d79ea
            CItemDisplayWnd* wnd = g_pItemDisplayWnd;
            if (wnd->IsActivated) {
                wnd->Deactivate();
            } else {
                wnd->SetSpell((int)(short)g_pCharInfo->SpellBook[globalIndex], 1, -1);
                g_pItemDisplayWnd->Activate();
            }
        }
    }
}
