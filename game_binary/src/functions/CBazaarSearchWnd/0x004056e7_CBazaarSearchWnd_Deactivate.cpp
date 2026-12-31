#include "CTradeWnd.h"
#include "CItemDisplayWnd.h"
#include "CCharacterSelect.h"
#include "EQPlayer.h"
#include "CBazaarSearchWnd.h"
#include "EQMisc.h"

// 0x004056e7 CBazaarSearchWnd_Deactivate
#include "CXWnd.h"
void CBazaarSearchWnd::Deactivate()   // 0x004056e7
{ StoreIniListWnd((CListWnd*)(int)ItemList, "ItemList");   /* 0x00570500, the base class's member */ Activated = 0; ((CXWnd*)(this))->Show(0, 1); } // 0x00572310   // 0x005fba2c
