#include "CItemDisplayWnd.h"

// 0x0042359a CItemDisplayWnd_UpdateStrings
// Zeal calls this address through a helper of its own, trigger_item_display_redraw (mouseover_display.cpp:183-184), not a
// name for the member.
#include "Interlocked.h"

#include "CXStr.h"

#include "CStmlWnd.h"


void CItemDisplayWnd::UpdateStrings()   // 0x0042359a
{
    if (ItemDescription) {
        ItemDescription->SetSTMLText(DisplayText, 0, 0); // 0x00588e50
    }
    SetWindowTextA(WindowTitle);
}
