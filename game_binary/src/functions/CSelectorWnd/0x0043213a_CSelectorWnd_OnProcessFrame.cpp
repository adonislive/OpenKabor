#include "CDisplay.h"
#include "CButtonWnd.h"
#include "CPetInfoWnd.h"
#include "COptionsWnd.h"
#include "CInventoryWnd.h"
#include "CHotButtonWnd.h"
#include "CHelpWnd.h"
#include "CFriendsWnd.h"
#include "CCastSpellWnd.h"
#include "CBuffWindow.h"
#include "CActionsWnd.h"
// 0x0043213a CSelectorWnd_OnProcessFrame
// Mac (__ZN12CSelectorWnd14OnProcessFrameEv), PPC and MMOBUGS's list; the override of CXWnd::OnProcessFrame 0x00573490.
// Ours: UpdateSelectorWindowButtonStates. Once 250 ms (0xFA) have passed since LastTimer, it sets the nine toggle
// buttons' checks from their windows' Activated.
// __thiscall, this=ESI, 9 SetCheck calls gated by timer/visibility

#include "CSelectorWnd.h"   // the real class (includes CXWnd.h)




int CSelectorWnd::OnProcessFrame()   // 0x0043213a
{
    if (Activated) {
        int now = g_pDisplay->GameTimeMs;
        if (now - LastTimer >= 0xfa) {
            LastTimer = now;
            (ToggleButton[0]->*(void (CButtonWnd::*)(char))&CButtonWnd::SetCheck)(g_pCastSpellWnd->Activated);   // 0x00595790 (definer takes bool)
            (ToggleButton[1]->*(void (CButtonWnd::*)(char))&CButtonWnd::SetCheck)(g_pActionsWnd->Activated);   // 0x00595790; cast kept on purpose (measured): without it the code differs
            (ToggleButton[2]->*(void (CButtonWnd::*)(char))&CButtonWnd::SetCheck)(g_pInventoryWnd->Activated);   // 0x00595790; cast kept on purpose (measured): without it the code differs
            (ToggleButton[3]->*(void (CButtonWnd::*)(char))&CButtonWnd::SetCheck)(g_pPetInfoWnd->Activated);   // 0x00595790; cast kept on purpose (measured): without it the code differs
            (ToggleButton[4]->*(void (CButtonWnd::*)(char))&CButtonWnd::SetCheck)(g_pFriendsWnd->Activated);   // 0x00595790; cast kept on purpose (measured): without it the code differs
            (ToggleButton[5]->*(void (CButtonWnd::*)(char))&CButtonWnd::SetCheck)(g_pOptionsWnd->Activated);   // 0x00595790; cast kept on purpose (measured): without it the code differs
            (ToggleButton[6]->*(void (CButtonWnd::*)(char))&CButtonWnd::SetCheck)(g_pHotButtonWnd->Activated);   // 0x00595790; cast kept on purpose (measured): without it the code differs
            (ToggleButton[7]->*(void (CButtonWnd::*)(char))&CButtonWnd::SetCheck)(g_pBuffWindow->Activated);   // 0x00595790; cast kept on purpose (measured): without it the code differs
            (ToggleButton[8]->*(void (CButtonWnd::*)(char))&CButtonWnd::SetCheck)(g_pHelpWnd->Activated);   // 0x00595790; cast kept on purpose (measured): without it the code differs
        }
    }
    return CXWnd::OnProcessFrame();   // 0x00573490 (was the stand-in CSel_uswb::g_0x00573490())
}
