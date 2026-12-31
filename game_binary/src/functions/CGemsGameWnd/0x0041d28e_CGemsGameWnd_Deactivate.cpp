#include "CTradeWnd.h"
#include "CItemDisplayWnd.h"
#include "CCharacterSelect.h"
#include "EQPlayer.h"
#include "CGemsGameWnd.h"
#include "EQMisc.h"

// 0x0041d28e CGemsGameWnd_Deactivate
#include "CXWnd.h"
void CGemsGameWnd::Deactivate()   // 0x0041d28e
{
    SetPause(1); // 0x0041d88a
    GameActive = 0;
    Show(0, 1); // 0x00572310
}
