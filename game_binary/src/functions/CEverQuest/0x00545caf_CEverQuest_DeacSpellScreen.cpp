#include "CDisplay.h"
#include "CSpellBookWnd.h"
#include "EQ_PC.h"
extern int g_0x0063beb0; // best guess: oldScreenMode_ptr

// 0x00545caf CEverQuest::DeacSpellScreen
extern "C" unsigned char g_0x008092d8;
#include "EQ_Main.h"

#include "CEverQuest.h"
#include "EQMisc.h"   // g_ScreenMode
void CEverQuest::DeacSpellScreen()   // 0x00545caf
{
    if (g_bNewUI) {
        if (!g_pCharInfo->Inventory[0])
            g_pDisplay->CursorHasItem = 0;
        if (g_pSpellBookWnd->Activated)
            g_pSpellBookWnd->Deactivate();
        return;
    }
    if (!g_pEQMain) return;
    if (g_pEQMain->CurrentScreen != 5) return;
    g_pEQMain->Meditating = 0;
    g_pEQMain->SpellbookOpenTime = 0;
    g_pEQMain->Deactivate();   // vtable slot 2
    g_pEQMain->CursorObject = 0;
    if (!g_pCharInfo->Inventory[0])
        g_pDisplay->CursorHasItem = 0;
    g_pEQMain->ReturnScreen = 0;
    g_pEQMain->MemorizingSpellId = -1;
    g_pEQMain->LearningSpellId = -1;
    g_pEQMain->CurrentScreen = 0;
    g_pEQMain->LastActionCode = -1;
    g_pEQMain->PressedAction = -1;
    g_pEQMain->ReleasedAction = -1;
    g_pEQMain->NeedsRedraw = 1;
    g_pEQMain->Activate();   // vtable slot 1
    if (g_0x0063beb0 == 2 && g_ScreenMode != 2) {
        g_ScreenMode = 2;
        g_pEQMain->NeedsRedraw = 1;
        g_pDisplay->ChangeVideoMode(0); // 0x004acc0f
    }
}
