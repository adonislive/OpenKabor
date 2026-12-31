#include "CButtonWnd.h"

// 0x00437b05 CTextEntryWnd_UpdateButtons
// MMOBUGS's list's name only (EQClasses.h:4481, void UpdateButtons(void), private; EQClasses.cpp:2765, between Callback
// 0x00437a7f and GetEntryText 0x00437be4, as this address sits in ours); Mac and PPC have no such name. Ours: Activate2.
// It enables OK while the entry's text is at least MinLength long. Callers: Activate 0x00437958, WndNotification 0x00437b5f.

#include "CXStr.h"


#include "CTextEntryWnd.h"
#include "CEditWnd.h"

#pragma optimize("y", off)
void CTextEntryWnd::UpdateButtons()   // 0x00437b05
{
    if (Entry != 0 && OK != 0) {
        CXStr text = Entry->GetWindowTextA();
        int len;
        if (text.rep != 0)
            len = *(int*)(text.rep + 8);
        else
            len = 0;
        OK->IsEnabled = (char)(len >= MinLength);
    }
}
#pragma optimize("y", on)
