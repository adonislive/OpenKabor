#include "COptionsWnd.h"
// 0x0042b25f COptionsWnd_Activate
#include "CXWnd.h"
void COptionsWnd::Activate()   // 0x0042b25f
{
    Show(1, 1); // 0x00572310
    Activated = 1;
}
