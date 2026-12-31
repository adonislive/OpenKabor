#include "CSocialEditWnd.h"
#include "CButtonWnd.h"
#include "CEditWnd.h"

// 0x004330a4 CSocialEditWnd_ClickedTextColorButton
// MMOBUGS's list's name only (EQClasses.h:4107, void ClickedTextColorButton(int), private; EQClasses.cpp:2615); Mac and
// PPC have no such name. Ours: UpdateSelectedSocialHotkey. For an index 0-19 it gives the name box that text colour
// button's colour (TCButton[i]) and stores the index in SelectedIndex. Callers: WndNotification 0x00432e9d, when
// TCButton[i] is clicked; UpdateControlsFromSocial 0x004330f6, with the social's stored colour.
// thiscall, 1 stack param



void CSocialEditWnd::ClickedTextColorButton(int hotkeyIndex)   // 0x004330a4
{
    if (hotkeyIndex < 0) return;
    if (hotkeyIndex >= 0x14) return;
    if (!NameInput) return;
    NameInput->TextColor = TCButton[hotkeyIndex]->TextColor;
    SelectedIndex = hotkeyIndex;
}
