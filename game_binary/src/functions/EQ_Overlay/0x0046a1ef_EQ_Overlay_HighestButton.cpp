
// 0x0046a1ef EQ_Overlay_HighestButton
// PPC's name (HighestButton__10EQ_OverlayFP9EQ_ButtonP8tagPOINT); Mac has none. Ours: CheckButtonPriorityConflict. It
// returns 0 when a button of higher Priority also takes the point, else 1: whether btn is the highest there. Caller:
// EQ_Overlay::MouseUp 0x0046a224 (with its two fold copies there).
#include "EQ_Button.h"
#include "EQ_Overlay.h"
int EQ_Overlay::HighestButton(EQ_Button* btn, int* pt) {   // 0x0046a1ef
    EQ_Button* cur = Buttons;
    while(cur) {
        if(cur->Priority > btn->Priority) {
            if(cur->handleMouseClickInButtonRect(pt)) return 0; // 0x0043fd75
        }
        cur = cur->Next;
    }
    return 1;
}
