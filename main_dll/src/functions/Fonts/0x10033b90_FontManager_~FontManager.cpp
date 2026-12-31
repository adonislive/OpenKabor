#include "Fonts.h"

// 0x10033b90 -- the destructor: frees all fonts, whoever still uses them
FontManager::~FontManager()
{
    if (fonts != 0) {
        while (fonts->count != 0) {
            CachedFont *font = (CachedFont *)removeLinkedListNode(fonts, fonts->first);
            delete font;
        }
        clearLinkedList(fonts);
        delete fonts;
    }
}
