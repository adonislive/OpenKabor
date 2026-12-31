#include "CDisplay.h"
#include "CAAWnd.h"

// 0x00401db9 CAAWnd_Activate

#include "CXWnd.h"


void CAAWnd::Activate()   // 0x00401db9
{
    if (!Initialized) {
        Init(); // 0x00401bc3
    }
    Update();
    UpdateTime = g_pDisplay->GameTimeMs;
    Show(1, 1); // 0x00572310
    Activated = 1;
}
