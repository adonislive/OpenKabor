#include "CDisplay.h"
#include "CBreathWnd.h"

// 0x00408c5a CBreathWnd_Init
// MMOBUGS's list's name (EQClasses.h:904, void Init(void)); ours: UpdateBreathWindowTimer. It sets LastTimer to
// g_pDisplay->GameTimeMs. Callers: the constructor 0x00408bee and Activate 0x00408c6c, as CBankWnd::Init 0x00404749 is called
// from its constructor 0x00404605 and Activate 0x00404758. MMOBUGS's other CBreathWnd entries are all in our code
// (Deactivate as the fold 0x00419e3c, the destructor as the fold 0x0042edb3).
void CBreathWnd::Init()   // 0x00408c5a
{
    LastTimer = g_pDisplay->GameTimeMs;
}
