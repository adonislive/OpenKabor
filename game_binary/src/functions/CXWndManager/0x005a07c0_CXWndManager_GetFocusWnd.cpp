
// 0x005a07c0 CXWndManager::GetFocusWnd (Mac, MMOBUGS EQClasses.h:5085 CXWnd* GetFocusWnd() const): the focus window
#include "CXWndManager.h"
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
CXWnd* CXWndManager::GetFocusWnd() const   // 0x005a07c0
{
    return FocusWnd;
}
