#include "CDisplay.h"
#include "CCastSpellWnd.h"
// 0x0040a301 CCastSpellWnd_OnProcessFrame


// 0x0040a301 (the real virtual, so the vtable slot reaches it)
int CCastSpellWnd::OnProcessFrame()   // 0x0040a301
{
    if ((unsigned)(g_pDisplay->GameTimeMs - LastUpdate) > 0x3e8) {
        RefreshSpellGemButtons(); // 0x0040a7d3
    }
    return CXWnd::OnProcessFrame();   // 0x00573490
}
