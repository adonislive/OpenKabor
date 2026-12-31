#include "Fonts.h"

// 0x100339a0 -- makes the font. Returns false when Windows can't
bool CachedFont::create(const LOGFONTA *settings)
{
    this->settings = *settings;
    font = CreateFontIndirectA(settings);
    return font != 0;
}
