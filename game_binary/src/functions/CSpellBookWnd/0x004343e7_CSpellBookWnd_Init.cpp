#include "CSpellBookWnd.h"
#include "CDisplay.h"

// 0x004343e7 CSpellBookWnd_Init
// MMOBUGS's list's name only (EQClasses.h:4173, void Init(void), private; EQClasses.cpp:2666, between the
// constructor 0x0043412e and Activate 0x0043441f, as this address sits in ours); Mac and PPC have no such name. Ours:
// InitDisplay; the file was UpdateSpellBookDisplay, 0x004352ff's name. It resets the selection, the memorize and
// scribe state and the timestamp, then calls UpdateSpellBookDisplay 0x004352ff. Caller: Activate 0x0043441f, before it shows the book.
void CSpellBookWnd::Init()   // 0x004343e7
{
    SelectedSpell = -1;
    ScribeTicksLeft = 0;
    MemorizingSpellIndex = -1;
    MemorizingSpellId = -1;
    ScribeIndex = -1;
    Timestamp = g_pDisplay->GameTimeMs;
    UpdateSpellBookDisplay();   // 0x004352ff
}
