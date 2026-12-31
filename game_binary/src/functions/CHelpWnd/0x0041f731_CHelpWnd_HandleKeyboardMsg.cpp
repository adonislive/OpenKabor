#include "CXWnd.h"
#include "dinput.h"   // the DIK_ scan codes
#include "CHelpWnd.h"   // the real class, before the optimize pragmas
#include "CStmlWnd.h"

// 0x0041f731 CHelpWnd_HandleKeyboardMsg

#pragma optimize("gs", on)
#pragma optimize("y", off)



int CHelpWnd::HandleKeyboardMsg(unsigned int msg, unsigned int flags, bool down)   // 0x0041f731
{
    unsigned int fcopy = flags;
    flags &= 0x00ffffff;  // AND BYTE [+0xf], 0 = handled = 0
    unsigned char b2 = (unsigned char)((fcopy >> 2) & 1);
    unsigned char b0 = (unsigned char)(fcopy & 1);
    unsigned char b1 = (unsigned char)((fcopy >> 1) & 1);
    if (down) {
        switch (msg) {
        case DIK_PRIOR:
            if (b0 && !b1 && !b2) {
                CXWnd* p = Display;
                if (p) p->SetVScrollPos(p->VScrollPos - 0x62);
                *((unsigned char*)&flags + 3) = 1;
            }
            break;
        case DIK_NEXT:
            if (b0 && !b1 && !b2) {
                CXWnd* p = Display;
                if (p) p->SetVScrollPos(p->VScrollPos + 0x62);
                *((unsigned char*)&flags + 3) = 1;
            }
            break;
        }
    }
    return *((unsigned char*)&flags + 3) ? 0 : -1;
}
