#include "CCastSpellWnd.h"

// 0x0040a25f CCastSpellWnd_Init
// MMOBUGS's list's name only (EQClasses.h:1032, void Init(void)); ours: ResetSpellWindowState. It sets LastUpdate = 0.
// Caller: Activate 0x0040a267. The same pattern as CBankWnd::Init 0x00404749 and CBreathWnd::Init 0x00408c5a.
void CCastSpellWnd::Init()   // 0x0040a25f
{
    LastUpdate = 0;
}
