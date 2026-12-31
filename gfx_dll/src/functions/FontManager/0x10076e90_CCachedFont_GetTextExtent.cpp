/* 0x10076e90 CCachedFont::GetTextExtent: the width of a text's widest line, in points of the screen; nothing is wrapped, only a line
   break ends a line. */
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

int CCachedFont::GetTextExtent(CXStr text) const
{
    int widest = 0;
    int width = 0;

    text.SetEncoding(StringEncodingUnicode);
    for (int i = 0; i < text.GetLength(); i++) {
        wchar_t character = text.GetUnicode(i);

        if (character == '\n' || character == '\r') {
            width = 0;
        } else {
            width += GetWidth(character);
            if (width > widest)
                widest = width;
        }
    }
    return widest;
}
