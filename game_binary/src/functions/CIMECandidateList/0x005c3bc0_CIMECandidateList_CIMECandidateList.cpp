// 0x005c3bc0 CIMECandidateList::CIMECandidateList (MMOBUGS EQClasses.h:2322): keeps the manager (+0x00) and its window handle
// (CIMEManager::getWindowHandle 0x005a8d50, +0x04), clears the list window (+0x08) and the composition (+0x0C)

#pragma optimize("t", on)
#include "CIMECandidateList.h"
#include "CIMEManager.h"
CIMECandidateList::CIMECandidateList(CIMEManager* owner)   // 0x005c3bc0
{
    Manager = owner;
    ListWnd = 0;
    Composition = 0;
    hwnd = owner->getWindowHandle();   // 0x005a8d50
}
// CIMEStatusBar::CIMEStatusBar (MMOBUGS EQClasses.h:2389): the same code, which the link folds here; CIMEManager 0x005a8530 builds its
// status bar with it -- fold line
#include "CIMEStatusBar.h"
CIMEStatusBar::CIMEStatusBar(CIMEManager* owner)   // 0x005c3bc0
{
    Manager = owner;
    StatusLabel = 0;
    Composition = 0;
    hwnd = owner->getWindowHandle();   // 0x005a8d50
}
#pragma optimize("", on)
