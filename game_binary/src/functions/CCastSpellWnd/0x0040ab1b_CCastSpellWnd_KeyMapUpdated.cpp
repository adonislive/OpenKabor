#include "CCastSpellWnd.h"
#include "CButtonWnd.h"
#include "CTradeWnd.h"
#include "CItemDisplayWnd.h"
#include "CCharacterSelect.h"
#include "CXWnd.h"
#include "EQPlayer.h"
#include "EQMisc.h"

// 0x0040ab1b CCastSpellWnd_KeyMapUpdated
extern int g_0x007cd94c;
extern int g_0x007cdd4c;
#pragma optimize("gy", on)
void CCastSpellWnd::KeyMapUpdated() {
    if (SpellBook) {
        SpellBook->SetKeyTooltip(g_0x007cd94c, g_0x007cdd4c);
    }
}
#pragma optimize("s", on)
