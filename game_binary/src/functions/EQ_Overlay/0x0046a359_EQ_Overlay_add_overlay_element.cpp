// 0x0046a359 EQ_Overlay_add_overlay_element [SEH frame]
// Our code's name, kept. Mac (__ZN10EQ_Overlay9AddButtonEsP7tagRECTsssss) and PPC (AddButton__10EQ_OverlayFsP7tagRECTsssss) call
// it AddButton, the 7-argument overload of AddButton 0x0046a401: it adds a button with a priority. Declared as that
// overload it raises MainThread 0x005589d1's SEH scope-table name from $T5879 to $T5880 (link_facts/scope_tables.txt:3),
// as 0x0046a14b's rename does, which builds 0 of 4 (probed in a scratch copy of the headers).

#include "EQ_Button.h"

#include "EQ_Overlay.h"

void EQ_Overlay::add_overlay_element(short elemId, int* rect, short upImage, short downImage, short state, short mode, short prio)   // 0x0046a359
{
    EQ_Button* elem = new EQ_Button();   // 0x0043fd0d
    elem->SetRect_EQ(rect); // 0x0043fd33
    elem->Priority = prio;
    elem->Id = elemId;
    elem->UpImage = upImage;
    elem->DownImage = downImage;
    if (state)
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
