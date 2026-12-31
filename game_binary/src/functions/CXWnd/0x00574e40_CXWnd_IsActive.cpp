#include "CSkillsSelectWnd.h"
#include "CXWndManager.h"
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr: the address of the window manager pointer
// 0x00574e40 CXWnd::IsActive -- MMOBUGS bool IsActive() const: the window manager's IsWindowActive 0x005a0d90 for this window. It
// returns char: as bool it compiles 16 bytes longer, converting IsWindowActive 0x005a0d90's char result (measured).
#include "CXWnd.h"
char CXWnd::IsActive() const   // 0x00574e40
{
    return (*g_ppCXWndManager)->IsWindowActive((CXWnd*)(this)); // 0x00809c34; 0x005a0d90
}
