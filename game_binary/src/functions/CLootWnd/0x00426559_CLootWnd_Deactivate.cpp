#include "CTradeWnd.h"
#include "CItemDisplayWnd.h"
#include "CCharacterSelect.h"
#include "CLootWnd.h"
#include "EQPlayer.h"
#include "EQMisc.h"

// 0x00426559 CLootWnd_Deactivate
// Mac (__ZN8CLootWnd10DeactivateEb), PPC (Deactivate__8CLootWndFb), MMOBUGS's list (EQClasses.h:2789, (bool)) and Zeal
// (looting.cpp:664 hooks it as "CLootWndDeactivate"); ours: DoorLoading. The overload of the virtual Deactivate() 0x0042651f:
// it calls that, then with the flag set FinalizeLoot 0x00426576. Callers: CDisplay::DeactivateMainUI 0x004a7705,
// HandleWorldMessage 0x004e829f, CEverQuest::ReportDeath 0x00528e16.
void CLootWnd::Deactivate(bool param)   // 0x00426559
{
    Deactivate();
    if (param) {
        FinalizeLoot(); // 0x00426576
    }
}
