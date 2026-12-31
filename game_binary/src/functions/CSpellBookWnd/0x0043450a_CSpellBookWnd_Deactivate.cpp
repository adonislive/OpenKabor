#include "EQPlayer.h"
#include "CCastSpellWnd.h"
#include "CSpellBookWnd.h"

// 0x0043450a CSpellBookWnd_Deactivate

#include "CXWnd.h"




void CSpellBookWnd::Deactivate()   // 0x0043450a
{
    Activated = 0;
    ((CXWnd*)(this))->Show(0, 1); // 0x00572310
    if (g_pCastSpellWnd)
        g_pCastSpellWnd->SpellBookDeactivating(); // 0x0040ab09
    if (g_pSelf->StandingState == 0x6e && CachedSittingState == 0)
        g_pSelf->ChangeStance(0x64); // 0x0050be3c
    StopSpellBookAction(); // 0x00435531
}
