#include "CHotButtonWnd.h"

// 0x0041fac6 CHotButtonWnd_Activate
#include "CXWnd.h"
void CHotButtonWnd::Activate()   // 0x0041fac6
{
    Init(); // 0x0041fab4
    UpdatePage(); // 0x00420969
    Show(1, 1); // 0x00572310
    Activated = 1;
}
