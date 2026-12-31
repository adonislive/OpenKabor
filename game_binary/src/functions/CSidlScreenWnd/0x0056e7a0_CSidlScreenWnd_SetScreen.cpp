
// 0x0056e7a0 CSidlScreenWnd_SetScreen



#include "CSidlScreenWnd.h"
#pragma optimize("t", on)

void CSidlScreenWnd::SetScreen(CXStr param)   // 0x0056e7a0; the CXStr stays by value: MMOBUGS's CXStr* builds 0 of 4
{
    SidlScreen = param;
    LoadSidlScreen();
}
#pragma optimize("", on)
