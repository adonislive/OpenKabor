#include "Text.h"

// 0x1000b700 -- draws text, with a new line at each \n and wherever width is full. lineHeight -1 is the font's own. lines gets the number of lines.
// Mistakes of the DLL: last gets the address of the last line in lineText, which is gone when the function returns (0x10003a60 reads it); a word that is
// wider than a line and stands at its start is left out, and when no text follows it, the next line is what lineText holds after it; and a server's text
// with 0x800 characters or more in a line (showPollDialog passes one) runs over lineText
void __cdecl text_draw_wrapped(UISurface *surface, int x, int y, int width, int color, const wchar_t *text, int font, int weight,
                               int *lines, const wchar_t **last, int lineHeight)
{
    bool wrapped;
    HDC dc;
    const wchar_t *next;
    int most;                           // so many characters of a line are measured, at most
    SIZE size;
    wchar_t lineText[0x800];
    int count;
    int height;
    wchar_t *end;
    wchar_t *at;
    const wchar_t *from;
    int top;

    if (text != 0) {
        top = y;
        next = text;
        if (width > 600)
            most = 300;
        else
            most = width / 2;
        surface->surface->GetDC(&dc);
        SetTextColor(dc, color);
        SetBkMode(dc, TRANSPARENT);
        SetTextAlign(dc, 0);
        height = font_select(dc, font, weight);
        if (lineHeight == -1)
            lineHeight = height;
        if (lines != 0)
            *lines = 0;
        do {
            from = next;
            next = wcschr(from, L'\n');
            if (next != 0) {
                count = next - from;
                wcsncpy(lineText, from, count);
                lineText[count] = 0;
                next++;
            } else {
                wcscpy(lineText, from);
            }
            do {
                wrapped = false;
                count = wcslen(lineText);
                if (count > most)
                    count = most;
                GetTextExtentPoint32W(dc, lineText, count, &size);
                end = &lineText[count];
                if (size.cx > width) {
                    wrapped = true;
                    do {
                        at = end - 1;
                        while (*at != L' ' && at > lineText)
                            at--;
                        if (at == lineText)
                            break;
                        end = at;
                        GetTextExtentPoint32W(dc, lineText, at - lineText + 1, &size);
                    } while (size.cx > width);
                    *at = 0;
                    TextOutW(dc, x, top, lineText, wcslen(lineText));
                    wcscpy(lineText, end + 1);
                } else {
                    TextOutW(dc, x, top, lineText, wcslen(lineText));   // as above: the DLL has the call twice
                }
                top += lineHeight;
                if (lines != 0)
                    (*lines)++;
                if (last != 0)
                    *last = lineText;   // Mistake of the DLL: lineText is gone when the caller reads it
            } while (wrapped);
        } while (next != 0);
        surface->surface->ReleaseDC(dc);
    }
}
