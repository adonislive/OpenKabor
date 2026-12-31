#include "Fonts.h"

// 0x10033ca0 -- returns the font with these settings, and makes it when there is none yet. Returns 0 when there is no memory for the record, and when
// Windows can't make the font. A font that Windows couldn't make is kept as 0, and later calls with these settings get that 0 too
HFONT FontManager::getFontFor(const LOGFONTA *settings)
{
    for (LinkedListNode *node = fonts->first; node != 0; node = node->next) {
        CachedFont *cached = (CachedFont *)node->data;
        if (cached != 0 && cached->matches(settings)) {
            cached->users++;
            return cached->font;
        }
    }
    CachedFont *font = new CachedFont;
    if (font == 0)
        return 0;
    LOGFONTA copy = *settings;           // create takes a copy too; the DLL makes this one as well
    font->create(&copy);
    font->users++;
    insertLinkedListNodeAfter(fonts, 0, font);
    return font->font;
}
