#include "CTextureFont.h"
#include "CEditWnd.h"
// 0x005a3a00 CEditWnd::GetCharIndexPt (MMOBUGS; our earlier name: PointFromTextPosition): the point of a text position: its line's
// top and the width of the shown text before it on that line, plus the horizontal offset (GetHorzOffset, slot 63, 0x005a4300)
#include "Interlocked.h"

#include "CXStr.h"
#include "CXPoint.h"


#pragma optimize("t", on)
CXPoint CEditWnd::GetCharIndexPt(int textPosition) const   // 0x005a3a00
{
    CXPoint pt(0, 0);
    if (!FontPointer) return pt;

    CXRect rect = GetClientRect();   // slot 54
    int fontHeight = FontPointer->GetHeight();
    struct { int leftA; int topA; } v;
    v.leftA = rect.left;
    v.topA = rect.top;
    pt.x = rect.left;
    pt.y = rect.top;

    if (textPosition < 0 || textPosition > (Text.rep ? ((int*)Text.rep)[2] : 0)) return pt;
    int lineIdx = GetLineForPrintableChar(textPosition); // 0x005a22e0
    if (lineIdx < 0) return pt;
                pt.y = lineIdx * fontHeight + v.topA;
                int lineStartPos = LineBreaks.Pages[lineIdx >> LineBreaks.PageShift][LineBreaks.PageMask & lineIdx];
                int xOff = textPosition - lineStartPos;
                CXStr localCxStr = GetDisplayString();   // slot 64, 0x005a3890
                if (xOff == 0) {
                    if (MouseInsideFlag && lineIdx > 0) {
                        pt.y -= fontHeight;
                        int prev = lineIdx - 1;
                        int* pStart = &LineBreaks.Pages[prev >> LineBreaks.PageShift][LineBreaks.PageMask & prev];
                        CXStr byVal = ((CXStr*)&localCxStr)->Mid(*pStart, GetLineLength(prev)); // 0x005a2330; Mid 0x004136d5
                        pt.x = v.leftA + FontPointer->GetTextExtent(*(CXStr*)&byVal);   // 0x005a48b0
                    }
                } else {
                    CXStr byVal = ((CXStr*)&localCxStr)->Mid(lineStartPos, xOff);   // 0x004136d5
                    pt.x = v.leftA + FontPointer->GetTextExtent(*(CXStr*)&byVal);   // 0x005a48b0
                }
                int adj = GetHorzOffset();   // slot 63
                unsigned int flags = WindowStyleFlags >> 16;
                pt.x += adj;
                if (flags & 1) pt.y -= VScrollPos;
                else pt.y += (rect.bottom - rect.top - fontHeight) / 2;
                return pt;
}
#pragma optimize("", on)
