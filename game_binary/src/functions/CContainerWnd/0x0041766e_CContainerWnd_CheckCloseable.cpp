#include "CContainerWnd.h"
#include "CControlTemplate.h"

// 0x0041766e CContainerWnd_CheckCloseable


void CContainerWnd::CheckCloseable()   // 0x0041766e
{
    char closeable = !ContainsNoDrop(); // 0x004176b9

    if ((int)DoneButton) {
        DoneButton->IsEnabled = closeable;
    }

    if (!closeable) {
        WindowStyleFlags &= ~8;
        BorderOn = 0;
    } else if (!BorderOn) {
        int val = ((CControlTemplate*)SidlPiece)->Style;
        BorderOn = 1;
        WindowStyleFlags |= val;
    }
}
