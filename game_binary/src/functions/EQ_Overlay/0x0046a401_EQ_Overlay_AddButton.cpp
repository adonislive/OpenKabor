
// 0x0046a401 EQ_Overlay::AddButton [SEH frame]

#include "EQ_Button.h"

#include "EQ_Overlay.h"

void EQ_Overlay::AddButton(short elemId, int* rect, short upImage, short downImage, short state, short mode)   // 0x0046a401
{
    EQ_Button* elem = new EQ_Button();   // 0x0043fd0d
    elem->SetRect_EQ(rect); // 0x0043fd33
    elem->Id = elemId;
    elem->Priority |= (short)-1;
    short vis = state;
    elem->UpImage = upImage;
    elem->DownImage = downImage;
    if (vis)
        elem->Set(1, 0); // 0x0043fdb9
    else
        elem->Set(0, 0); // 0x0043fdb9
    elem->Mode = mode;

    EQ_Button* cur = Buttons;
    if (!cur) {
        Buttons = elem;
    } else {
        while (cur->Next) {
            cur = cur->Next;
        }
        cur->Next = elem;
        elem->Next = 0;
    }
}
