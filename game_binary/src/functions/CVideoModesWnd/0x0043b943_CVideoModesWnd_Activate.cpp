// CVideoModesWnd - C++ recovery

// 0x0043b943 CVideoModesWnd_Activate
// Mac (__ZN14CVideoModesWnd8ActivateEv), PPC (Activate__14CVideoModesWndFv) and MMOBUGS's list (EQClasses.cpp:560) name
// it as our code does.
#include "CVideoModesWnd.h"
void CVideoModesWnd::Activate()   // 0x0043b943
{
    Show(1, 1); // 0x00572310
    Activated = 1;
}
