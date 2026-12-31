#include "CNoteWnd.h"   // the real class (includes CXWnd.h)
#include "dinput.h"   // the DIK_ scan codes
// 0x00429691 CNoteWnd_HandleKeyboardMsg

#pragma optimize("s", on)



int CNoteWnd::HandleKeyboardMsg(unsigned int keyCode, unsigned int modifierKeys, bool isKeyDown)   // 0x00429691
{
    unsigned char bit2 = (unsigned char)((modifierKeys >> 2) & 1);
    unsigned char bit0 = (unsigned char)(modifierKeys & 1);
    unsigned char bit1 = (unsigned char)((modifierKeys >> 1) & 1);

    CXWnd* scr;

    if (!isKeyDown) goto fall;

    switch ((int)keyCode) {   // the stand-in's signed key code
    case DIK_NEXT:
        if (!bit0 || bit1 || bit2) goto fall;
        scr = Note;
        if (!scr) return 0;
        scr->SetVScrollPos(scr->VScrollPos + 0x62);
        return 0;
    case DIK_PRIOR:
        if (!bit0 || bit1 || bit2) goto fall;
        scr = Note;
        if (!scr) return 0;
        scr->SetVScrollPos(scr->VScrollPos - 0x62);
        return 0;
    default:
        break;
    }

fall:
    return CXWnd::HandleKeyboardMsg(keyCode, modifierKeys, isKeyDown); // 0x00574ea0
}
