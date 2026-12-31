#include "CXWndManager.h"
#include "CPetitionQWnd.h"
// 0x0042d81d CPetitionQWnd_Deactivate (54B; split from 0x0042d7c8 range)
extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr: the address of the window manager pointer

#include "CXWnd.h"
#include "CListWnd.h"



void CPetitionQWnd::Deactivate()   // 0x0042d81d
{
    if ((*g_ppCXWndManager)->GetFocusWnd() == (CXWnd*)GMInput) { // 0x00809c34; 0x005a07c0
        PetitionList->SetFocus(); // 0x00572290
    }
    Activated = 0;
    Show(0, 1); // 0x00572310
}
