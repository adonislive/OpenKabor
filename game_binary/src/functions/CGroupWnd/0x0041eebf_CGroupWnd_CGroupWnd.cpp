#include "CGroupWnd.h"
// 0x0041eebf CGroupWnd::CGroupWnd
// Twin: CContainerWnd::CContainerWnd 0x00416ae1 (uses 0x0056e1e0 CSidlScreenWnd::CSidlScreenWnd (4-arg) with -1, 0)


extern "C" int  sprintf(char*, const char*, ...);

#include "CXStr.h"

#include "CSidlScreenWnd.h"
#include "CControlTemplate.h"


// 0x0041eebf CGroupWnd::CGroupWnd
CGroupWnd::CGroupWnd(int* parent)
    : CSidlScreenWnd((CXWnd*)parent, CXStr("GroupWindow"), -1, 0)   // 0x005fd218
{
    if (SidlPiece) {
        WindowStyleFlags |= ((CControlTemplate*)SidlPiece)->Style | 0x800;
        CreateChildren();
        InviteButton  = (CXWnd*)GetChildItem(CXStr("InviteButton"));   // 0x005fd208
        DisbandButton = (CXWnd*)GetChildItem(CXStr("DisbandButton"));   // 0x005fd1f8
        FollowButton  = (CXWnd*)GetChildItem(CXStr("FollowButton"));   // 0x005fd1e8
        DeclineButton = (CXWnd*)GetChildItem(CXStr("DeclineButton"));   // 0x005fd1d8
        for (int i = 0; i < 5; i++) {
            char buf[100];
            sprintf(buf, "PetGauge%d", i + 1);   // 0x005fd1cc
            PetGauge[i] = (CXWnd*)GetChildItem(CXStr(buf));
        }
        Activated = 0;
        IsInvited = 0;
        LastUpdateTime = 0;
        ShowPets = 1;
        CreateLocalMenu();   // 0x0041f30d
    }
}
