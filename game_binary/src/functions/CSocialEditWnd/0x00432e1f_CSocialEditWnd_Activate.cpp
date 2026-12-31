#include "CSocialEditWnd.h"

// 0x00432e1f CSocialEditWnd_Activate
// thiscall, 1 stack param

#include "CXWnd.h"

void CSocialEditWnd::Activate(int socialIndex)   // 0x00432e1f
{
    Init(); // 0x00432e0a
    SocialPage = socialIndex / 12;
    SocialLine = socialIndex % 12;
    UpdateControlsFromSocial(); // 0x004330f6
    Show(1, 1); // 0x00572310
    Activated = 1;
}
