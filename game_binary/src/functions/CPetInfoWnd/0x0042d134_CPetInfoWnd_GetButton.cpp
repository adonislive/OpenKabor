#include "CPetInfoWnd.h"

// 0x0042d134 CPetInfoWnd_GetButton


CButtonWnd* CPetInfoWnd::GetButton(int buttonId)   // 0x0042d134
{
    switch (buttonId) {
        case 1: return (CButtonWnd*)AttackButton;
        case 2: return (CButtonWnd*)GuardButton;
        case 3: return (CButtonWnd*)LostButton;
        case 4: return (CButtonWnd*)SitButton;
        case 5: return (CButtonWnd*)BackButton;
        case 6: return (CButtonWnd*)FollowButton;
        case 7: return (CButtonWnd*)TauntButton;
        default: return 0;
    }
}
