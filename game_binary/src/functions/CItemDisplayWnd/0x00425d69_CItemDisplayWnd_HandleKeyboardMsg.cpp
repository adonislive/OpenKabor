#include "CStmlWnd.h"
#include "dinput.h"   // the DIK_ scan codes
#include "CXWnd.h"
#include "CItemDisplayWnd.h"   // the real class, before the optimize pragma

// 0x00425d69 CItemDisplayWnd_HandleKeyboardMsg

#pragma optimize("gsy", on)



int CItemDisplayWnd::HandleKeyboardMsg(unsigned int msg, unsigned int flags, bool down)   // 0x00425d69
{
    bool handled = false;
    unsigned char a = (unsigned char)(flags >> 2);
    unsigned char b = (unsigned char)(flags >> 1);
    if ((flags & 1) && down && (((unsigned char)~a & (unsigned char)~b) & 1)) {
        switch (msg) {
        case DIK_PRIOR:
            {
                CXWnd* p = ItemDescription;
                if (p) p->SetVScrollPos(p->VScrollPos - 0x28);
                handled = true;
            }
            break;
        case DIK_NEXT:
            {
                CXWnd* p = ItemDescription;
                if (p) p->SetVScrollPos(p->VScrollPos + 0x28);
                handled = true;
            }
            break;
        }
    }
done:
    return handled ? 0 : -1;
}
