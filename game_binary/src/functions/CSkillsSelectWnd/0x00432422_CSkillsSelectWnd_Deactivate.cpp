#include "CTradeWnd.h"
#include "CItemDisplayWnd.h"
#include "CCharacterSelect.h"
#include "EQPlayer.h"
#include "CSkillsSelectWnd.h"
#include "EQMisc.h"

// 0x00432422 CSkillsSelectWnd_Deactivate
#include "CXWnd.h"
#include "CListWnd.h"
void CSkillsSelectWnd::Deactivate()   // 0x00432422
{
    SkillSelectorList->ClearAllSel(); // 0x00579cc0
    Activated = 0;
    Show(0, 1); // 0x00572310
}
