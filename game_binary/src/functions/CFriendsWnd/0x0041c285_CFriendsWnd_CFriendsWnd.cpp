#include "CXWnd.h"
#include "CFriendsWnd.h"
#include "CEditWnd.h"
#include "CListWnd.h"
#include "CEditBaseWnd.h"
// 0x0041c285 CFriendsWnd::CFriendsWnd
// Twin: CSoulmarkWnd::CSoulmarkWnd 0x00433258, CTrainWnd::CTrainWnd 0x00439f9c (0x0056e1e0 CSidlScreenWnd::CSidlScreenWnd (4-arg) ctor pattern)



#include "CXStr.h"

#include "CSidlScreenWnd.h"
#include "CControlTemplate.h"




// 0x0041c285 CFriendsWnd::CFriendsWnd
CFriendsWnd::CFriendsWnd(int* parent)
    : CSidlScreenWnd((CXWnd*)parent, CXStr("FriendsWindow"), -1, 0)   // 0x005fcfd0
{
    if (SidlPiece) {
        AddButton = 0;
        DeleteButton = 0;
        ContactButton = 0;
        WhoButton = 0;
        NameInput = 0;
        FriendsList = 0;
        IgnoreAddButton = 0;
        IgnoreDeleteButton = 0;
        IgnoreNameInput = 0;
        IgnoreList = 0;
        Subwindows = 0;

        WindowStyleFlags |= ((CControlTemplate*)SidlPiece)->Style | 0x800;
        CreateChildren();
        Activated = 0;

        AddButton = (CXWnd*)GetChildItem(CXStr("AddButton"));   // 0x005fcfc4
        WhoButton = (CXWnd*)GetChildItem(CXStr("WhoButton"));   // 0x005fcfb8
        DeleteButton = (CXWnd*)GetChildItem(CXStr("DeleteButton"));   // 0x005fcfa8
        ContactButton = (CXWnd*)GetChildItem(CXStr("ContactButton"));   // 0x005fcf98

        if ((int*)AddButton) AddButton->IsEnabled = 0;
        if ((int*)DeleteButton) DeleteButton->IsEnabled = 0;

        NameInput = (CEditWnd*)GetChildItem(CXStr("NameInput"));   // 0x005fcf8c
        if (NameInput) {
            NameInput->FilterMode = 1;
            NameInput->SetMaxChars(0xf); // 0x0040401c
        }

        FriendsList = (CListWnd*)GetChildItem(CXStr("FriendsList"));   // 0x005fcf80
        if (FriendsList) {
            FriendsList->SetColors(-1, 0xffffff00, 0xff808080); // 0x0057c7b0
            FriendsList->SetColumnJustification(0, 1); // 0x005792d0
            FriendsList->WindowStyleFlags &= 0xffdfffff;
        }

        IgnoreAddButton = (CXWnd*)GetChildItem(CXStr("IgnoreAddButton"));   // 0x005fcf70
        IgnoreDeleteButton = (CXWnd*)GetChildItem(CXStr("IgnoreDeleteButton"));   // 0x005fcf5c

        if ((int*)IgnoreAddButton) IgnoreAddButton->IsEnabled = 0;
        if ((int*)IgnoreDeleteButton) IgnoreDeleteButton->IsEnabled = 0;

        IgnoreNameInput = (CEditWnd*)GetChildItem(CXStr("IgnoreNameInput"));   // 0x005fcf4c
        if (IgnoreNameInput) {
            IgnoreNameInput->FilterMode = 1;
            IgnoreNameInput->SetMaxChars(0xf); // 0x0040401c
        }

        IgnoreList = (CListWnd*)GetChildItem(CXStr("IgnoreList"));   // 0x005fcf40
        if (IgnoreList) {
            IgnoreList->SetColors(-1, 0xffffff00, 0xff808080); // 0x0057c7b0
            IgnoreList->SetColumnJustification(0, 1); // 0x005792d0
            IgnoreList->WindowStyleFlags &= 0xffdfffff;
        }

        Subwindows = (CXWnd*)GetChildItem(CXStr("Subwindows"));   // 0x005fb2e4
    }
}
