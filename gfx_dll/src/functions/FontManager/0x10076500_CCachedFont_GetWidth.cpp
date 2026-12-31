/* 0x10076500 CCachedFont::GetWidth: the width of a character in points of the screen; the character is made if it has to be, and it never
   fails: the -1 would be for no memory, but CreateCachedFontGlyph 0x100756d0 has crashed on its NULL pointer then. */
// COMPILE_FLAGS: /O2
#include "FontManager.h"

int CCachedFont::GetWidth(wchar_t character) const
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
