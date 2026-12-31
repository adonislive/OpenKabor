// 0x0057c7b0 CListWnd::SetColors (Mac, MMOBUGS SetColors(unsigned long, unsigned long, unsigned long)): TextColor, HighlightColor
// and SelectedColor

#include "CListWnd.h"
#pragma optimize("t", on)

void CListWnd::SetColors(unsigned long textColor, unsigned long highlightColor, unsigned long selectedColor) {   // 0x0057c7b0
    TextColor = textColor;
    HighlightColor = highlightColor;
    SelectedColor = selectedColor;
}

#pragma optimize("", on)
