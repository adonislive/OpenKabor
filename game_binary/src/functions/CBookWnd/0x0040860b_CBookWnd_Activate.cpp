#include "CBookWnd.h"

// 0x0040860b CBookWnd_Activate
#include "CXWnd.h"
void CBookWnd::Activate()   // 0x0040860b
{
    ShowButtons(); // 0x00408aa4
    DisplayText(); // 0x00408719
    Show(1, 1); // 0x00572310
    Activated = 1;
    SetFocus(); // 0x00572290
}
