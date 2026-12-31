#include "CTradeWnd.h"
#include "CItemDisplayWnd.h"
#include "CCharacterSelect.h"
#include "EQPlayer.h"
#include "CXWndManager.h"
extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr: the address of the window manager pointer
#include "EQMisc.h"
// 0x00573a80 CXWnd::BringToFront (Zeal's BasicWnd::BringToFront, which passes 1; MMOBUGS, Mac BringToTop(bool)): the window manager's
// BringWndToTop 0x005a0b40 (this, arg). Was the stand-in CXWnd_btt_bm1::g_0x00573a80(int).

#pragma optimize("t", on)
void CXWnd::BringToFront(bool param)   // 0x00573a80
{
    (*g_ppCXWndManager)->BringWndToTop(this, param); // 0x00809c34; 0x005a0b40
}
#pragma optimize("", on)
