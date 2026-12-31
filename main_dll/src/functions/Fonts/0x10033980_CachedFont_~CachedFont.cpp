#include "Fonts.h"

// 0x10033980 -- the destructor: deletes the font
CachedFont::~CachedFont()
{
    if (font != 0)
        DeleteObject(font);
    users = 0;
}
