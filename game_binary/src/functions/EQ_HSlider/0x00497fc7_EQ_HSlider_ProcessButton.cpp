#include "EQ_DragItem.h"
#include "CDisplay.h"
#include "EQ_PC.h"
extern "C" int g_0x007d0254; // best guess: g_actionInProgress; C, decided for this address
#include "EQ_Main.h"

#include "EQ_HSlider.h"
#include "EQMisc.h"   // g_WaitingForServerAck
// 0x00497fc7 EQ_HSlider::ProcessButton (slot 0)
// 0x00497fc7
void EQ_HSlider::ProcessButton(short mouseButton, short buttonId)
{
    if (Active == 0)
        return;

    if ((g_pEQMain != 0 && g_WaitingForServerAck != 0)
        || g_pCharInfo->Inventory[0] != 0
        || g_pDisplay->CursorMoneyType != 0
        || g_pDisplay->CursorHasHotButton != 0) {
        Cancelled = 1;
        this->Deactivate();
        return;
    }

    if (mouseButton == 0 && MouseDown != 0) {
        if (buttonId >= 1 && buttonId <= 3)
            PressedButton = buttonId;
        if (buttonId == 4)
            Dragging = 1;
    } else {
        switch (buttonId) {
        case 0:
            TrackHeld ^= 1;
            if (TrackHeld != 0
                && g_pDragItem->CursorRect[3] >= ThumbRect[1])
                TrackHeld = 0;
            break;
        case 1:
            g_pEQMain->NeedsRedraw = 1;
            TrackHeld = 0;
            this->Deactivate();
            break;
        case 2:
            AdjustScrollPosition(-1); // 0x004980b6
            break;
        case 3:
            AdjustScrollPosition(1); // 0x004980b6
            break;
        }
    }
}
