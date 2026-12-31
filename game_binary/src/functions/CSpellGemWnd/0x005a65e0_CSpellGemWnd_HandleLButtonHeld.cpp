#include "CSpellGemWnd.h"
// 0x005a65e0 CSpellGemWnd::HandleLButtonHeld (Mac, MMOBUGS): while a left press holds (StoredColor bit 0): unchecks the gem
// (SetCheck 0x005a6960) and sends the parent message 0x16 (WndNotification, slot 33, CXWnd's 0x00575470)

#include "CXWnd.h"




#pragma optimize("t", on)
int CSpellGemWnd::HandleLButtonHeld(int x, int y, unsigned int flags)   // 0x005a65e0
{
    if (StoredColor & 1) {
        CXRect rect = ((CXWnd*)(this))->GetScreenRect(); // 0x005751c0
        unsigned int flagsHi = (*(volatile unsigned int*)&flags) >> 0x10;
        SetCheck(0);   // 0x005a6960
        if (x >= rect.left && x < rect.right &&
            y >= rect.top && y < rect.bottom &&
            flagsHi != 1 &&
            ParentWnd != 0)
        {
            CXWnd* p = ParentWnd;
            p->WndNotification(this, 0x16, 0)   /* slot 33 */;
        }
    }
    return 0;
}
#pragma optimize("", on)
