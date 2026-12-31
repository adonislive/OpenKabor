#include "CSpellBookWnd.h"

// 0x00435234 CSpellBookWnd_DisplaySpellInfo
// Zeal's name at this address (game_ui.h:1222-1224, DisplaySpellInfo(const BasicWnd* src_wnd)); MMOBUGS's list calls it
// HandleSpellInfoDisplay(CXWnd*) (EQClasses.h:4172, EQClasses.cpp:2723); Zeal ranks first. It finds the clicked window
// among the 16 Spell[i] and shows that slot's spell (DisplaySpellInfo(int) 0x0043525a).
// Callers: WndNotification 0x004345cb (three calls).
// thiscall, 1 stack param


void CSpellBookWnd::DisplaySpellInfo(CXWnd* wnd)   // 0x00435234
{
    for (int i = 0; i < 16; i++) {
        if (wnd == (CXWnd*)Spell[i]) {
            DisplaySpellInfo(i); // 0x0043525a
            return;
        }
    }
}
