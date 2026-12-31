#include "CEditWnd.h"
// 0x005a2330 CEditWnd::GetLineLength (Mac, MMOBUGS): a line's length, from the line breaks (the last line's from the text's length); 0 outside them
#pragma optimize("t", on)
int CEditWnd::GetLineLength(int lineIndex) const   // 0x005a2330
{
    if (lineIndex < 0 || lineIndex >= LineBreaks.Count)
        return 0;
    if (lineIndex == LineBreaks.Count - 1) {
        int endPos = *(int**)&Text ? *(int*)((char*)*(int**)&Text + 8) : 0;
        return endPos - LineBreaks.Pages[lineIndex >> LineBreaks.PageShift][LineBreaks.PageMask & lineIndex];
    }
    ArrayClass2<int>* a = &LineBreaks;   // on purpose: the right term reads LineBreaks through this pointer, the left term directly, for eqgame's load order
    int next = lineIndex + 1;
    return LineBreaks.Pages[next >> LineBreaks.PageShift][LineBreaks.PageMask & next]
         - a->Pages[lineIndex >> a->PageShift][a->PageMask & lineIndex];
}
#pragma optimize("", on)
