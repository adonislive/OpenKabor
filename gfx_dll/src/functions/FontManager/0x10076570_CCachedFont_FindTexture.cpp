/* 0x10076570 CCachedFont::FindTexture: the number of the texture that holds a character, or -1. */
// COMPILE_FLAGS: /O2
#include "FontManager.h"

int CCachedFont::FindTexture(wchar_t character) const
{
    int texture = -1;

    if (glyphsByCharacter[character].node != NULL) {
        CCachedFontGlyphNode* node = glyphsByCharacter[character].node;

        if (node->glyph.inTexture)
            texture = node->glyph.textureInfo.textureNumber;
    }
    return texture;
}
