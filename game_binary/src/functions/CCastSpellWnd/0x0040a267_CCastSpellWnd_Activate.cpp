#include "CSpellBookWnd.h"
#include "EQ_PC.h"
#include "CCastSpellWnd.h"

// 0x0040a267 CCastSpellWnd::Activate

#include "EQ_Character.h"
#include "CXWnd.h"
void CCastSpellWnd::Activate()   // 0x0040a267
{
    if (g_pCharInfo->IsSpellcaster()) {
        Init(); // 0x0040a25f
        UpdateSpellGems(-1);
        KeyMapUpdated();
        Show(1, 1); // 0x00572310
        Activated = 1;
    }
}
