#include "COptionsWnd.h"
// 0x0042a9b5 COptionsWnd_InitKeyboardPage
// MMOBUGS's list's name only (EQClasses.h:3028, void InitKeyboardPage(void), private; EQClasses.cpp:2297, between
// SyncColorPage 0x0042a953 and InitKeyboardAssignments 0x0042a9d7, as this address sits in ours); Mac and PPC have no such name. Ours:
// UpdateKeyboardAssignmentList, a Mac and PPC name that Zeal gives, at its address, to 0x0042b07b (game_ui.h:1123).
// It sets up the keyboard page: InitKeyboardAssignments 0x0042a9d7, the filter box to its first choice (SetChoice
// 0x005a1860), then refills the assignment list (UpdateKeyboardAssignmentList 0x0042b07b). Caller: the constructor 0x004297b5.
#include "CComboWnd.h"
void COptionsWnd::InitKeyboardPage()   // 0x0042a9b5
{
    InitKeyboardAssignments(); // 0x0042a9d7
    if (KeyboardFilterCombobox) {
        KeyboardFilterCombobox->SetChoice(0); // 0x005a1860
    }
    UpdateKeyboardAssignmentList(); // 0x0042b07b
}
