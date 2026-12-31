/* 0x100752e0 CCachedFont::CCachedFont: only sets members; Init 0x10075480 makes the font. */
// COMPILE_FLAGS: /O2
#include "FontManager.h"

CCachedFont::CCachedFont(CFontManager* manager, EAvailableLogFonts entry, int textures, int size)
    : bitmapBits(NULL), logFontNumber(entry), fontManager(manager), maxTextures(textures), textureSize(size), lockedVertices(NULL)
{
}
