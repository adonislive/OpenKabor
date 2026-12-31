/* 0x100756d0 CCachedFont::CreateCachedFontGlyph: measures a character, adds it to the font's characters, draws it and puts it into a
   texture. */
// COMPILE_FLAGS: /O2
#include "FontManager.h"

void CCachedFont::CreateCachedFontGlyph(wchar_t character) const
{
    CCachedFontGlyphInfo glyph;
    CCachedFontGlyphTextureInfo info;
    CCachedFontGlyphNode* node;
    wchar_t text[2];
    SIZE size;

    text[0] = character;
    text[1] = 0;
    glyph.inTexture = false;
    if (!GetTextExtentPoint32W(characterDC, text, 1, &size))
        GetLastError();
    glyph.width = size.cx;
    glyph.character = character;
    node = glyphList.InsertAndNew(glyph);
    glyphsByCharacter[character].node = node;
    GetFreeTexturePieceWrapper(character, &info);
    DrawCharacter(character);
    CopyBitmapToTexture(info);
    node->glyph.inTexture = true;
    node->glyph.textureInfo = info;
}
