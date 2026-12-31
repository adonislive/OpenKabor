#include "CBuffWindow.h"

// 0x00408f83 CBuffWindow_Activate
#include "CXWnd.h"
void CBuffWindow::Activate()   // 0x00408f83
{
    Init(); // 0x00408f3e
    Show(1, 1); // 0x00572310
    Activated = 1;
}
