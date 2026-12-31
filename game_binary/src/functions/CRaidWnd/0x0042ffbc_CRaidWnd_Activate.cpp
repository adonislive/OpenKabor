#include "CRaidWnd.h"

// 0x0042ffbc CRaidWnd_Activate
#include "CXWnd.h"
void CRaidWnd::Activate()   // 0x0042ffbc
{
    if ((int)SidlPiece) {
        Init(); // 0x0042ff98
        Show(1, 1); // 0x00572310
        Activated = 1;
    }
}
