#include "EQMisc.h"

// 0x0046a19a EQ_Overlay_GetButton
// Mac (__ZN10EQ_Overlay9GetButtonEs) and PPC (GetButton__10EQ_OverlayFs) name it; ours: FindOverlayElementById. It
// returns the button in Buttons whose Id matches, or 0. Caller: EQ_Columns 0x004cbb8b (three calls).
#include "EQ_Overlay.h"
#include "EQ_Button.h"
EQ_Button* EQ_Overlay::GetButton(short id)   // 0x0046a19a
{
    EQ_Button* node = Buttons;
    while (node) {
        if (node->Id == id)
            return node;
        node = node->Next;
    }
    return 0;
}
