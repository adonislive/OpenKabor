#include "CEditBaseWnd.h"

// 0x005a74f0 CEditBaseWnd::SetSel (Mac, MMOBUGS EQClasses.h:1568, eqgame.h:444 0x5A74F0): sets the selection, both ends inside the text, the end
// within MaxChars and not before the start
#pragma optimize("t", on)


void CEditBaseWnd::SetSel(int start, int end)   // 0x005a74f0
{
    int textLen;
    if (*(int**)&Text != 0) {
        textLen = (*(int**)&Text)[2];
    } else {
        textLen = 0;
    }

    int maxLenV = MaxChars;

    if (start < 0) start = 0;
    if (start > textLen) start = textLen;

    if (end < 0) end = start;

    if (maxLenV != -1 && end > maxLenV) end = maxLenV;

    if (end > textLen) end = textLen;

    if (end < start) end = start;
    Caret_Start = start;
    Caret_End = end;
}
