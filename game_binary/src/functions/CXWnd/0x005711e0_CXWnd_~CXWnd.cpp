// 0x005711e0 CXWnd::~CXWnd: deletes the child windows, then leaves the manager (RemoveWnd 0x0059e610). The CXStr members (+0x60, +0x64,
// +0x84) and RuntimeTypes' page table (+0xB8) are destroyed after the body; FreeRep 0x00575dc0 / operator delete 0x005c63b3 may throw (state changes kept).
#include "CXWndManager.h"
extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr: the address of the window manager pointer


#include "CXWnd.h"
#pragma optimize("t", on)


CXWnd::~CXWnd()   // 0x005711e0
{
    HasChildren = 0;
    HasSiblings = 0;
    while (CXWnd* p = GetFirstChildWnd()) {
        p->HasChildren = 0;
        p->HasSiblings = 0;
        delete p;
    }
    (*g_ppCXWndManager)->RemoveWnd(this);   // 0x00809c34; 0x0059e610
}
