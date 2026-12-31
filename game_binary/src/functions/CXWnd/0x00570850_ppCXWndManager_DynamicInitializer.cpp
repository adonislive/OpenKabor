#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)

#include "CXWndManager.h"   // g_pCXWndManager
extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr (CXWnd_data.cpp)
// 0x00570850 ppCXWndManager_DynamicInitializer

void ppCXWndManager_DynamicInitializer()   // 0x00570850
{
    g_ppCXWndManager = &g_pCXWndManager;   // 0x00809c34; 0x00809db4; CXWnd::sm_pMgr = the window manager pointer's address
}
