#include "EQ_ItemData.h"
#include "CTradeWnd.h"
#include "CItemDisplayWnd.h"
#include "CCharacterSelect.h"
#include "EQPlayer.h"
#include "EQMisc.h"

// 0x005a8b20 CIMEManager::turnImeOn (MMOBUGS, Mac; our earlier name: disableIMEAndCleanup): gives the window its IME context back (enableIme 0x005a8b80 with 1) and sets state 0
#include "CIMEManager.h"
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
void CIMEManager::turnImeOn()   // 0x005a8b20
{
    enableIme(1); // 0x005a8b80
    setInputState(0); // 0x005a8d10
}
