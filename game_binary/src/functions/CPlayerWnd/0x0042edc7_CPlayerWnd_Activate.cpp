#include "CPlayerWnd.h"
// CPlayerWnd - C++ recovery

// 0x0042edc7 CPlayerWnd_Activate
void CPlayerWnd::Activate()   // 0x0042edc7
{
    Init(); // 0x0042edb8
    Activated = 1;
    Show(1, 1); // 0x00572310
}
// was here: a copy of CPlayerWnd::WndNotification (0x0042ef01, its own file CPlayerWnd/0x0042ef01_...) as CPlayerWnd_wn::WndNotification;
// no object referenced it and it spelled ?CheckMenuItem@CPlayerWnd_wn@@QAEXXZ and _g_0x0056e920, which no file defines (not-in-audit unit).
