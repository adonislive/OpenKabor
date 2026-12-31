
// 0x0057d0d0 CListWnd::SetVScrollPos (Mac, MMOBUGS SetVScrollPos(int); slot 60): CXWnd's 0x005746b0, then CalculateFirstVisibleLine
// 0x0057ba10; returns the base's result

#include "CListWnd.h"

#pragma optimize("t", on)



// 0x0057d0d0
int CListWnd::SetVScrollPos(int pos)
{
    int previousPosition = CXWnd::SetVScrollPos(pos);   // 0x005746b0 (the base-class member, called directly)
    CalculateFirstVisibleLine();
    return previousPosition;
}
