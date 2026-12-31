#include "CXWndManager.h"
#include "CSoulmarkWnd.h"

// 0x004336dc CSoulmarkWnd_Deactivate

extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr: the address of the window manager pointer

#include "CXWnd.h"



void CSoulmarkWnd::Deactivate()   // 0x004336dc
{
    if ((*g_ppCXWndManager)->GetFocusWnd() == (CXWnd*)MarkInput) // 0x00809c34; 0x005a07c0
        ((CXWnd*)((CSoulmarkWnd*)List))->SetFocus(); // 0x00572290
    Clear(); // 0x00433cfb
    Activated = 0;
    Show(0, 1); // 0x00572310
}
