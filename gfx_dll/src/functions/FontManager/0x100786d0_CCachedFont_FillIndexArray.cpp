/* 0x100786d0 CCachedFont::FillIndexArray: finds where each line of a text wrapped at `width` starts and puts that into `starts` (the
   first is 0). Gives the number of lines; 0 when `width` is 0 or less or the first letter is wider than it. `end` gets the width of the
   last line; `begin` is only added to that, when there is just one line. */
// COMPILE_FLAGS: /O2
#include "FontManager.h"

/* the body of GetWidth 0x10076500, which the DLL has inline here too */
inline int CCachedFont::GetWidth(wchar_t character) const
{
    CCachedFontGlyphNode* node = NULL;
    int width;

    if (character < glyphsByCharacter.GetCount())
        node = glyphsByCharacter[character].node;
    width = -1;
    if (node != NULL) {
        width = node->glyph.width;
    } else {
        node = GetCachedFontGlyph(character);
        if (node != NULL)
            width = node->glyph.width;
    }
    return width;
}

/* the first function of a file is laid out another way; this one was not the first */
extern inline void UNUSED_first()
{
}

int CCachedFont::FillIndexArray(CXStr text, int width, ArrayClass2<int>& starts, int begin, int* end) const
{
    int lines = 0;
    int space = -1;
    int used = 0;
    int length = begin;
    int y = 0;                              /* how far down the line is; nothing reads it */
    wchar_t previous = 0;
    int count;
    wchar_t line[200];                      /* the first 200 letters of the line; nothing reads them */

    starts.SetCount(0);
    starts.AddElement(0);
    if (width <= 0) {
        if (end != NULL)
            *end = 0;
        return 0;
    }
    count = 0;
    text.SetEncoding(StringEncodingUnicode);
    for (int i = 0; i < text.GetLength(); i++) {
        wchar_t c = text.GetUnicode(i);

        used += GetKerning(previous, c);
        used += GetWidth(c);
        if (c == L' ')
            space = i;
        if (c == L'\n') {
            starts.AddElement(i + 1);
            lines++;
            y += GetHeight();
            length = 0;
            used = 0;
            space = -1;
            count = 0;
            previous = 0;
        } else if (used > width) {
            if (space < 0) {
                if (i == 0)
                    return 0;
                i--;
            } else {
                i = space;
            }
            starts.AddElement(i + 1);
            lines++;
            y += GetHeight();
            length = 0;
            used = 0;
            space = -1;
            count = 0;
            previous = 0;
        } else {
            length += GetKerning(previous, c);
            if (count < 200)
                line[count++] = c;
            length += GetWidth(c);
            previous = c;
        }
    }
    if (end != NULL)
        *end = length;
    return lines + 1;
}
