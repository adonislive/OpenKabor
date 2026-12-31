#include "CGemsGameWnd.h"
#include "EQPlayer.h"
// Verify: python tools/verify.py <addr> <obj> <func_name>

#include "EQMisc.h"

// 0x0041d272 CGemsGameWnd_Activate
// Mac (__ZN12CGemsGameWnd8ActivateEv), PPC (Activate__12CGemsGameWndFv) and MMOBUGS's list (EQClasses.h:1972); ours:
// InitializeAndShowGemsGameWindow. It updates the display (UpdateDisplay 0x0041e6f2), shows the window and sets
// GameActive. Caller: the /gems command 0x004fa556.
#include "CXWnd.h"
void CGemsGameWnd::Activate()   // 0x0041d272
{
    UpdateDisplay(); // 0x0041e6f2
    Show(1, 1); // 0x00572310
    GameActive = 1;
}
