#include "CEditWnd.h"
#include "CTextureFont.h"
// 0x005a2660 CEditWnd::SelectableCharFromPoint (Mac, MMOBUGS): the index of the character at a point; -1 without a font
#include "Interlocked.h"

#include "CXStr.h"

// (local struct CXRect: now CXRect.h)
#include "CXPoint.h"


#pragma optimize("t", on)
int CEditWnd::SelectableCharFromPoint(CXPoint pt) const   // 0x005a2660
{
    int value;
    int extent;
    int lineIdx;
    int lineEnd;
    int lineStart;

    if (FontPointer == 0) {
        return -1;
    }
    value = FontPointer->GetHeight();
    CXRect rect = GetClientRect();   // slot 54
    CXStr result;
    if (value == 0) {
        return 0;
    }
    if (((char)(WindowStyleFlags >> 0x10) & 1) != 0) {
        pt.y = pt.y + VScrollPos;
    }
    pt.x -= GetHorzOffset();   // slot 63
    lineIdx = (pt.y - rect.top) / value;
    if (lineIdx >= LineBreaks.Count) {
        if (Text.rep != 0) {
            lineStart = *(int*)(Text.rep + 8);
        } else {
            lineStart = 0;
        }
        return lineStart;
    }
    if (lineIdx < 0) {
        return 0;
    }
    lineStart = LineBreaks.Pages[lineIdx >> LineBreaks.PageShift][LineBreaks.PageMask & lineIdx];
    if (pt.x < rect.left) {
        lineEnd = lineStart;
        goto LAB_28b3;
    }
    if ((((char)(WindowStyleFlags >> 0x10) & 1) != 0) && (pt.x > rect.right)) {
        if (lineIdx == LineBreaks.Count - 1) {
            if (Text.rep != 0) {
                lineEnd = *(int*)(Text.rep + 8);
                goto LAB_28b3;
            }
            lineEnd = 0;
            goto LAB_28c7;
        }
        { ArrayClass2<int>* a = &LineBreaks; lineEnd = a->Pages[(lineIdx + 1) >> a->PageShift][a->PageMask & (lineIdx + 1)]; }
        goto LAB_28b3;
    }
    {
        int counter;
        for (counter = 0; counter < GetLineLength(lineIdx); counter++) { // 0x005a2330
            result = ((CXStr*)&Text)->Mid(lineStart, counter + 1);   // Mid 0x004136d5 (non-const in CXStr.h); CXStr::operator=(const CXStr&) 0x00576140
            extent = FontPointer->GetTextExtent(result);   // 0x005a48b0 (the definer's struct name)
            if (extent + rect.left > pt.x) goto LAB_28a7;
        }
        goto LAB_28b8;
LAB_28a7:
        lineEnd = counter + lineStart;
    }
LAB_28b3:
    if (lineEnd != -1) goto LAB_28c7;
LAB_28b8:
    value = GetLineLength(lineIdx); // 0x005a2330
    lineEnd = value + lineStart;
LAB_28c7:
    value = 0;
    while (value < item_link_count) {
        if ((lineEnd >= LinkStartIndex[value]) && (lineEnd < LinkEndIndex[value])) {
            lineEnd = LinkStartIndex[value];
            break;
        }
        value = value + 1;
    }
    return lineEnd;
}
#pragma optimize("", on)
