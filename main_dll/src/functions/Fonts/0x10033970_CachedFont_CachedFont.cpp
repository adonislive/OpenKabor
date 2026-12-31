#include "Fonts.h"

// 0x10033970 -- the constructor: no font yet
CachedFont::CachedFont() throw()
{
    font = 0;
    users = 0;
}
