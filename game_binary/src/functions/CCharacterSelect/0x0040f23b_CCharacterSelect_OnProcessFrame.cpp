#include "CConfirmationDialog.h"
#include "CCharacterSelect.h"

// 0x0040f23b CCharacterSelect::OnProcessFrame



// 0x0040f23b (the real virtual, so the vtable slot reaches it)
int CCharacterSelect::OnProcessFrame()   // 0x0040f23b
{
    CConfirmationDialog* dialog = g_pConfirmationDialog;   // 0x0063d5d4
    char dialogShown = 0;
    char buttonsEnabled = 1;
    if (dialog)
        dialogShown = dialog->Activated;
    if (CharButton[0])
        buttonsEnabled = CharButton[0]->IsEnabled;
    if (!dialogShown && !buttonsEnabled)
        EnableButtons(1); // 0x0040f1f1
    return CXWnd::OnProcessFrame();   // 0x00573490 (was the stand-in CXWnd_base::g_0x00573490())
}
