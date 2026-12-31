// CSpellBookWnd - C++ recovery
// All functions use naked asm for byte-identical match


// 0x004352c8 CSpellBookWnd_TurnToPage
#include "CSpellBookWnd.h"
void CSpellBookWnd::TurnToPage(int page)   // 0x004352c8
{
    if (!Activated) return;
    int max = 0x1e;
    if (page < 0) {
        SpellBookIndex = 0;
    } else if (page > max) {
        SpellBookIndex = max;
    } else {
        SpellBookIndex = page;
    }
    UpdateSpellBookDisplay();   // 0x004352ff (the class's own member)
}
