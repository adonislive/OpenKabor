/* 0x100738e0 CFontManager::CreateCachedFont: makes the font of an entry and puts it at the end of the list of fonts; NULL when Windows
   doesn't give what it needs (CCachedFont::Init 0x10075480). */
// COMPILE_FLAGS: /O2
#include "FontManager.h"

/* the first function of a file is laid out another way; this one was not the first */
extern inline void UNUSED_first()
{
}

CCachedFontNode* CFontManager::CreateCachedFont(EAvailableLogFonts entry) const
{
    CCachedFont* font = new CCachedFont((CFontManager*)this, entry, logFonts[entry].maxTextures, logFonts[entry].textureSize);
    CCachedFontNode* node = NULL;

    if (font != NULL) {
        if (font->Init(logFonts[entry], memoryDC) != 0)
            delete font;
        else
            node = fonts.InsertAndNew(font);
    }
    return node;
}
