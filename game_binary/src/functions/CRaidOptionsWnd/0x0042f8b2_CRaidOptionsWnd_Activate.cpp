#include "CRaidOptionsWnd.h"

// 0x0042f8b2 CRaidOptionsWnd_Activate
#include "CXWnd.h"
void CRaidOptionsWnd::Activate()   // 0x0042f8b2
{
    if ((int)SidlPiece) {
        Init(); // 0x0042f88e
        Show(1, 1); // 0x00572310
        Activated = 1;
    }
}
