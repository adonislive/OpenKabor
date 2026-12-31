// 0x00421b6f CInvSlot_~CInvSlot

#include "CInvSlot.h"
#include "CInvSlotWnd.h"

// 0x00421b6f -- on the header class
CInvSlot::~CInvSlot()   // the compiler stores the vtable (0x005e59e0)
{
    CInvSlotWnd* wnd = InvSlotWnd;
    Index = -1;
    int zero = 0;
    if (wnd != 0) {
        wnd->SubTexture = 0;
        InvSlotWnd = 0;
    }
    if (TextureAnimation != 0) {
        TextureAnimation = 0;
    }
}
