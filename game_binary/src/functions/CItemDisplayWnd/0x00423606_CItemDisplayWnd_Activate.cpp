#include "CItemDisplayWnd.h"

// 0x00423606 CItemDisplayWnd_Activate

#include "CXWnd.h"

void CItemDisplayWnd::Activate()   // 0x00423606
{
    UpdateStrings(); // 0x0042359a
    BringToFront(1); // 0x00573a80
    Show(1, 1); // 0x00572310
    IsActivated = 1;
}
