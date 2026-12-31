// 0x0057ba10 CListWnd::CalculateFirstVisibleLine (MMOBUGS CalculateFirstVisibleLine()): FirstVisibleLine = the first line whose
// bottom (the running total of GetItemHeight 0x0057b6d0) is past VScrollPos; 0 if none
// Source shape: the line count is read once through a pointer before the loop and again after each line, as eqgame reads it


#include "CListWnd.h"
#pragma optimize("t", on)

void CListWnd::CalculateFirstVisibleLine()
{
    int totalHeight = 0;
    int i = 0;
    FirstVisibleLine = 0;
    int* countPtr = &Lines.count;
    int n = *countPtr;
    while (i < n) {
        totalHeight += GetItemHeight(i);
        if (VScrollPos < totalHeight) {
            FirstVisibleLine = i;
            return;
        }
        n = Lines.count;
        i++;
    }
}
