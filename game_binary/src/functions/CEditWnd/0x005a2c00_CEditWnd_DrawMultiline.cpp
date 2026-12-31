#include "CEditWnd.h"
extern const int g_0x005eb770[]; // gTextColorTable (.rdata, const)
#include "CTextureFont.h"
// 0x005a2c00 CEditWnd::DrawMultiline (Mac, MMOBUGS; our earlier name: RenderEditWindowText)
#include "Interlocked.h"

struct CXRect_l {
    int left, top, right, bottom;
    CXRect_l() {}
    CXRect_l(int l, int t, int r, int b) : left(l), top(t), right(r), bottom(b) {}
};

struct XY { int cx; int cy; int sx; };

#include "CXStr.h"

#include "CXWnd.h"   // CXWnd::DrawColoredRect; the file's own rect type is CXRect_l


extern "C" int GetUserColor(int colorVal);                                            // 0x00437394; GetUserColor


#pragma optimize("t", on)
int CEditWnd::DrawMultiline() const   // 0x005a2c00
{

    CXRect clipRect = GetClientClipRect();   // 0x00574c10 (CXWnd.h; result unused)
    CXRect clientRect = GetClientRect();
    int fontHeight = 0;
    XY p;
    p.cx = clientRect.left;
    p.cy = clientRect.top;
    fontHeight = FontPointer->GetHeight();
    ((CEditWnd*)this)->ProcessText();   // 0x005a2a00 (non-const in Mac too, called from this const member)
    p.cx += GetHorzOffset();
    p.sx = p.cx;
    if ((unsigned char)(WindowStyleFlags >> 0x10) & 1) {
        p.cy -= VScrollPos;
    } else {
        int h = clientRect.bottom - clientRect.top;
        p.cy += (h - fontHeight) / 2;
    }

    int zero = 0;
    int startPos = zero;
    int currentLineIndex = zero;
    int nextLineIndex = zero;
    int* rep = (int*)Text.rep;   // the string's length is rep[2]
    int tagIndex = -1;
    int textLength = rep ? rep[2] : zero;
    if (item_link_count > zero) tagIndex = 10;

    int endPos = zero;
    if (textLength > 0) {
        do {
            int color = TextColor;
            int selStart = Caret_Start;
            bool isSelectedText = (startPos >= selStart && startPos < Caret_End);
            if (isSelectedText) {
                endPos = Caret_End;
            } else {
                if (selStart > 0 && startPos < selStart) {
                    endPos = selStart;
                } else {
                    endPos = textLength;
                }
            }


            int verticalOffset = tagIndex;
            int currentLimit = 0x2710;
            int nextTag = tagIndex;
            int nextBreakPos = 0x2710;
            int arrcount = LineBreaks.Count;
            if (currentLineIndex + 1 < arrcount) {
                nextBreakPos = LineBreaks.Pages[(currentLineIndex + 1) >> LineBreaks.PageShift][LineBreaks.PageMask & (currentLineIndex + 1)];
            }
            if (tagIndex >= 0) {
                if (tagIndex < 10) {
                    currentLimit = LinkEndIndex[tagIndex];
                    color = GetUserColor(g_0x005eb770[LinkTagType[tagIndex]]);   // 0x00437394
                    nextTag = tagIndex + 0xb;
                    if (tagIndex == item_link_count - 1) nextTag = -1;
                } else {
                    currentLimit = LinkStartIndex[tagIndex - 10];
                    nextTag = tagIndex - 10;
                }
            }
            if (currentLimit > nextBreakPos) {
                if (nextBreakPos <= endPos) {
                    endPos = nextBreakPos;
                    nextLineIndex = currentLineIndex + 1;
                }
            } else if (currentLimit < nextBreakPos) {
                if (endPos >= currentLimit) endPos = currentLimit;
                verticalOffset = nextTag;
            } else {
                if (endPos >= currentLimit) endPos = currentLimit;
                verticalOffset = nextTag;
                if (nextBreakPos <= endPos) {
                    endPos = nextBreakPos;
                    nextLineIndex = currentLineIndex + 1;
                }
            }

            CXStr textStr = ((CXStr*)&Text)->Mid(startPos, endPos - startPos);   // 0x004136d5 (non-const in CXStr.h)
            int textWidth = FontPointer->GetTextExtent(textStr);   // 0x005a48b0 (the definer's struct name)
            if (isSelectedText) {
                CXRect_l drawRect;
                drawRect.left = p.cx;
                drawRect.top = p.cy;
                drawRect.right = p.cx + textWidth;
                int rectBottom = p.cy + fontHeight;
                drawRect.bottom = rectBottom;
                CXWnd::DrawColoredRect(*(CXRect*)&drawRect, TextColor, clipRect); // 0x00574380
                color = ~color | 0xff000000;
            }
            FontPointer->DrawWrappedText(textStr, p.cx, p.cy,
                                                   textWidth, clipRect, color, 0, 0);

            p.cx += textWidth;
            if (nextLineIndex != currentLineIndex) {
                p.cx = p.sx;
                p.cy += fontHeight;
                currentLineIndex = nextLineIndex;
            }
            tagIndex = verticalOffset;
            startPos = endPos;
        } while (endPos < textLength);
    }
    return 0;
}
