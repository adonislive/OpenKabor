#include "CPetInfoWnd.h"
// 0x0042cbd6 CPetInfoWnd::CPetInfoWnd(int* parent)
// Twin: CPlayerWnd_CPlayerWnd (0x0042ed15) — same SEH+CXStr ctor pattern


#include "CXStr.h"

#include "CSidlScreenWnd.h"
#include "CControlTemplate.h"


// 0x0042cbd6
CPetInfoWnd::CPetInfoWnd(int* parent)
    : CSidlScreenWnd((CXWnd*)parent, CXStr("PetInfoWindow"), -1, 0)   // 0x005fdd08
{
    if (SidlPiece) {
        WindowStyleFlags |= ((CControlTemplate*)SidlPiece)->Style;
        CreateChildren();
        Activated = 0;
        GuardButton = (CXWnd*)GetChildItem(CXStr("GuardButton"));   // 0x005fdcfc
        AttackButton = (CXWnd*)GetChildItem(CXStr("AttackButton"));   // 0x005fdcec
        BackButton = (CXWnd*)GetChildItem(CXStr((const char*)"BackButton"));  // 0x005fd238
        SitButton = (CXWnd*)GetChildItem(CXStr("SitButton"));   // 0x005fdce0
        LostButton = (CXWnd*)GetChildItem(CXStr("LostButton"));   // 0x005fdcd4
        FollowButton = (CXWnd*)GetChildItem(CXStr("FollowButton"));   // 0x005fd1e8
        TauntButton = (CXWnd*)GetChildItem(CXStr("TauntButton"));   // 0x005fdcc8
    }
}
