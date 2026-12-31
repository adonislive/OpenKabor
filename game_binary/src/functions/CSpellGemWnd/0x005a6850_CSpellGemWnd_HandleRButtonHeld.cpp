#include "CSpellGemWnd.h"
// 0x005a6850 CSpellGemWnd::HandleRButtonHeld (Mac, MMOBUGS): while a right press holds (StoredColor bit 1): message 0x17 to the
// parent (WndNotification, slot 33, CXWnd's 0x00575470)

#include "CXWnd.h"




#pragma optimize("t", on)
int CSpellGemWnd::HandleRButtonHeld(int x, int y, unsigned int flags)   // 0x005a6850
{
    if (StoredColor & 2) {
        CXRect rect = ((CXWnd*)(this))->GetScreenRect(); // 0x005751c0
        unsigned int flagsHi = (*(volatile unsigned int*)&flags) >> 0x10;
        if (x >= rect.left && x < rect.right &&
            y >= rect.top && y < rect.bottom &&
            flagsHi != 1 &&
            ParentWnd != 0)
        {
            CXWnd* p = ParentWnd;
            p->WndNotification(this, 0x17, 0);
        }
    }
    return 0;
}
#pragma optimize("", on)
