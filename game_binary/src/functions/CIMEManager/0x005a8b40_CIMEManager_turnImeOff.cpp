
// 0x005a8b40 CIMEManager::turnImeOff (MMOBUGS, Mac; our earlier name: initializeIMESettings): takes the window's IME context away (enableIme 0x005a8b80 with 0) and sets state 2

#include "CIMEManager.h"
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
void CIMEManager::turnImeOff()   // 0x005a8b40
{
    enableIme(0); // 0x005a8b80
    setInputState(2); // 0x005a8d10
}
