#include "CDisplay.h"
#include "CSpellBookWnd.h"
#include "EQ_PC.h"

// 0x00434554 CSpellBookWnd_OnProcessFrame




int CSpellBookWnd::OnProcessFrame()   // 0x00434554
{
    if (Activated == 1) {
        if (SelectedSpell != -1)
            UpdateSpellBookDisplay(); // 0x004352ff

        if (g_pDisplay->GameTimeMs > Timestamp + 0xC8) {
            if (!IsVisible || IsMinimized ||
                (!g_pCharInfo->Inventory[0] && ScribeIndex != -1)) {
                StopSpellBookAction(); // 0x00435531
            }
            Timestamp = g_pDisplay->GameTimeMs;
        }
    }
    return CXWnd::OnProcessFrame();   // 0x00573490 (was the stand-in CSpellBookWnd_opf::g_0x00573490())
}
