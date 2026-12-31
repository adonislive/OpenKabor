#include "CXStr.h"
#include "CEditWnd.h"
#include "CXPoint.h"
#include "CTextureFont.h"
// 0x005a23e0 CEditWnd::PointFromPrintableChar (Mac, MMOBUGS; our earlier name: GetTextPositionCoordinates): where a printable character is drawn
#include "Interlocked.h"



#pragma optimize("t", on)
CXPoint CEditWnd::PointFromPrintableChar(int textPos) const   // 0x005a23e0
{
    if (FontPointer == 0)
        return CXPoint(-1, -1);

    CXRect clientRect = GetClientRect();   // slot 54
    int lineHeight = FontPointer->GetHeight();
    CXPoint coords;
    coords.x = clientRect.left;
    coords.y = clientRect.top;

    if (textPos < 0 || textPos > (Text.rep ? *(int*)(Text.rep + 8) : 0)) {
        return coords;
    }

    int lineIdx = GetLineForPrintableChar(textPos); // 0x005a22e0
    if (lineIdx < 0) {
        return coords;
    }

    coords.y += lineIdx * lineHeight;
    int high = lineIdx >> LineBreaks.PageShift;
    int** arr = LineBreaks.Pages;
    int lineStart = arr[high][lineIdx & LineBreaks.PageMask];
    int subLen = textPos - lineStart;

    if (subLen != 0) {
        CXStr substring = ((CXStr*)&Text)->Mid(lineStart, subLen);   // 0x004136d5
        coords.x += FontPointer->GetTextExtent(*(CXStr*)&substring);   // 0x005a48b0 (the definer's struct name)
    }

    int adjust = GetHorzOffset();   // slot 63
    coords.x += adjust;
    if ((char)(WindowStyleFlags >> 16) & 1) {
        coords.y -= VScrollPos;
    }
    return coords;
}
#pragma optimize("", on)
