/* 0x10076d10 CCachedFont::AddToTextureCount: for a character of a line that reaches into the clip rectangle, counts six more numbers of
   corners (two triangles) for its texture; one outside is marked as not to be drawn. A character in no texture is passed over. */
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

inline int CCachedFont::FindTexture(wchar_t character) const
{
    int texture = -1;

    if (glyphsByCharacter[character].node != NULL) {
        CCachedFontGlyphNode* node = glyphsByCharacter[character].node;

        if (node->glyph.inTexture)
            texture = node->glyph.textureInfo.textureNumber;
    }
    return texture;
}

void CCachedFont::AddToTextureCount(ArrayClass2<SUnicodeCharLine>* lines, int line, int index, CXRect clip) const
{
    SUnicodeCharLine* at = &(*lines)[line];
    SUnicodeCharPos* character = &at->characters[index];
    wchar_t c = character->code;
    int x = at->offsetX + character->x;
    int y = at->y;
    int texture = FindTexture(c);

    if (texture != -1) {
        if (x < clip.right && y < clip.bottom && y + charHeight >= clip.top && x + GetWidth(c) >= clip.left)
            textureBuffers[texture].indexCount += 6;
        else
            character->visible = false;
    }
}
