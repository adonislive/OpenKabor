// CGroupWnd - C++ recovery
#include "CGroupWnd.h"


// 0x0041f05c CGroupWnd::SetInvited
void CGroupWnd::SetInvited(char invited)
{
    IsInvited = invited;
    UpdateButtons(); // 0x0041f06e
}
// was here: a copy of CGroupWnd::OnProcessFrame (0x0041f029, its own file CGroupWnd/0x0041f029_..., which defines the same name
// ?OnProcessFrame@CGroupWnd_pf@@QAEXXZ -- a duplicate); the copy spelled ?OnProcessFrame@CXWnd_gpf@@QAEXXZ, which no file defines (not-in-audit unit).
