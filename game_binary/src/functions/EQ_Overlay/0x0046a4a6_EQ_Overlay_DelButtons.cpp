
// 0x0046a4a6 EQ_Overlay_DelButtons
#include "EQ_Overlay.h"
#include "EQ_Button.h"
void EQ_Overlay::DelButtons() {   // 0x0046a4a6
    EQ_Button* btn = Buttons;
    if(!btn) goto done;
    if(!btn->Next) goto last;
    { EQ_Button* nxt;
    do {
        nxt = btn->Next;
        delete btn;   // ~EQ_Button 0x0043777e (dedefine.txt renames the call to the shared ret) + operator delete 0x005c63b3
        btn = nxt;
    } while(nxt->Next);
    }
last:
    delete btn;   // ~EQ_Button 0x0043777e (dedefine.txt renames the call to the shared ret) + operator delete 0x005c63b3
done:
    Buttons = 0;
}
