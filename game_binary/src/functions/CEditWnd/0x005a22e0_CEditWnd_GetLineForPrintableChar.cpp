
// 0x005a22e0 CEditWnd::GetLineForPrintableChar (MMOBUGS; our earlier name: GetLineIndexFromPosition): the line a printable index is on (the last line break at or before it)
#pragma optimize("t", on)
#include "CEditWnd.h"
int CEditWnd::GetLineForPrintableChar(int textPosition) const   // 0x005a22e0
{
    int lineIndex = 0;
    while (lineIndex < LineBreaks.Count) {
        if (textPosition < LineBreaks.Pages[lineIndex >> LineBreaks.PageShift][LineBreaks.PageMask & lineIndex])
            break;
        lineIndex++;
    }
    return lineIndex - 1;
}
#pragma optimize("", on)
