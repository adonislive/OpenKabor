#include "CFriendsWnd.h"
#include "CListWnd.h"
// 0x0041c664 CFriendsWnd_Deactivate

extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr: the address of the window manager pointer

#include "CXWnd.h"
#include "CXWndManager.h"


void CFriendsWnd::Deactivate()   // 0x0041c664
{
    if ((void*)(*g_ppCXWndManager)->GetFocusWnd() == (void*)(int)NameInput ||   // 0x00809c34; 0x005a07c0
        (void*)(*g_ppCXWndManager)->GetFocusWnd() == (void*)(int)IgnoreNameInput) {   // 0x00809c34; 0x005a07c0
        if ((int)FriendsList)
            FriendsList->SetFocus(); // 0x00572290
    }
    Activated &= 0;
    ((CXWnd*)(this))->Show(0, 1); // 0x00572310
}
