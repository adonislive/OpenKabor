/* 0x10075840 CCachedFont::GetCachedFontGlyph: a character of the font, made or put back into a texture when it has to be. It goes to the
   end of the list: the one used last. */
// COMPILE_FLAGS: /O2
#include "FontManager.h"

CCachedFontGlyphNode* CCachedFont::GetCachedFontGlyph(wchar_t character) const
{
    CCachedFontGlyphNode* result = NULL;
    CCachedFontGlyphNode* node;

    if (glyphsByCharacter.GetCount() <= character)
        glyphsByCharacter.SetCount(character + 1);
    node = glyphsByCharacter[character].node;
    if (node != NULL) {
        if (!node->glyph.inTexture) {
            CCachedFontGlyphTextureInfo info;

            GetFreeTexturePieceWrapper(character, &info);
            DrawCharacter(character);
            CopyBitmapToTexture(info);
            node->glyph.inTexture = true;
            node->glyph.textureInfo = info;
        }
        glyphList.MoveToEnd(node);
        result = node;
    } else {
        CreateCachedFontGlyph(character);
        node = glyphsByCharacter[character].node;
        if (node != NULL)
            result = node;
    }
    return result;
}
