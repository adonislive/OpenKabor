#include "CFriendsWnd.h"
// 0x0041c641 CFriendsWnd_Activate
#include "CXWnd.h"


void CFriendsWnd::Activate()   // 0x0041c641
{
    UpdateFriendsList(); // 0x0041c56b
    UpdateIgnoreList(); // 0x0041c5d6
    ((CXWnd*)(this))->Show(1, 1); // 0x00572310
    Activated = 1;
}
