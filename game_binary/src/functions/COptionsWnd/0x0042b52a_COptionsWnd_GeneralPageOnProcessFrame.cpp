#include "COptionsWnd.h"
// 0x0042b52a COptionsWnd_GeneralPageOnProcessFrame
// Our descriptive name: ProcessGeneralOptionsTab. On the general page, OnProcessFrame 0x0042b2a2 (through 0x0042b3e3) calls it; it calls
// SyncGeneralPage 0x0042a4b2. GeneralPageOnProcessFrame is MMOBUGS's name (EQClasses.cpp); the Mac and PPC builds have no such function.
int COptionsWnd::GeneralPageOnProcessFrame()   // 0x0042b52a
{
    SyncGeneralPage();   // 0x0042a4b2
    return 0;
}
