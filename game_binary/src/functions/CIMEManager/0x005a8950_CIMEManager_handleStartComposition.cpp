// 0x005a8950 CIMEManager::handleStartComposition (MMOBUGS; our earlier name: CancelComposition): handles WM_IME_STARTCOMPOSITION
#pragma optimize("t", on)
#include "CIMEManager.h"
int CIMEManager::handleStartComposition()   // 0x005a8950
{
    if (imeIsOff()) // 0x005a8b70
        return 1;
    if (convMode & 0x10000)
        setInputState(0); // 0x005a8d10
    return 0;
}

// the second function at 0x005a8950 -- handleWndProc 0x005a8690 calls two distinct functions here
// (its two identical call tails stay apart in the binary: identical code folded at one address); the same code; fold line
// (MMOBUGS's handleEndComposition 0x005a8950, called for WM_IME_ENDCOMPOSITION; was the caller's stand-in CIMEMgrEnd::CancelComposition, the same address)
int CIMEManager::handleEndComposition()   // 0x005a8950
{
    if (imeIsOff()) // 0x005a8b70
        return 1;
    if (convMode & 0x10000)
        setInputState(0); // 0x005a8d10
    return 0;
}
