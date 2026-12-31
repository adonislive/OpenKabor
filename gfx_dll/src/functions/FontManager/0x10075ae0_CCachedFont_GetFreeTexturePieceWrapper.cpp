/* 0x10075ae0 CCachedFont::GetFreeTexturePieceWrapper: finds a place for a character: a free one in the font's textures, else one in a
   new texture if the font may have more, else the place of the character used longest ago, which then is in no texture. The place's
   right edge is set by the character's width. */
// COMPILE_FLAGS: /O2
#include "FontManager.h"

void CCachedFont::GetFreeTexturePieceWrapper(wchar_t character, CCachedFontGlyphTextureInfo* info) const
{
    CCachedFontGlyphTextureInfo piece;
    CCachedFontGlyphNode* node;

    textureAllocator.GetFreeTexturePiece(&piece);
    if (piece.textureNumber == -1) {
        if (textures.GetCount() < maxTextures) {
            CreateTexture(textureSize);
            textureAllocator.GetFreeTexturePiece(&piece);
        } else {
            node = glyphList.nextToReuse;
            node->glyph.inTexture = false;
            piece = node->glyph.textureInfo;
            while (glyphList.nextToReuse != NULL && !glyphList.nextToReuse->glyph.inTexture)
                glyphList.nextToReuse = glyphList.nextToReuse->next;
        }
    }
    node = glyphsByCharacter[character].node;
    if (node != NULL)
        piece.rect.right = piece.rect.left + node->glyph.width;
    *info = piece;
}
