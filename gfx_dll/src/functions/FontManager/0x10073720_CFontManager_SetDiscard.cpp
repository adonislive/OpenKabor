/* 0x10073720 CFontManager::SetDiscard: true: throw the buffers' contents away at the next lock and start at their front again; false:
   write behind what is there. */
// COMPILE_FLAGS: /O2
#include "FontManager.h"

void CFontManager::SetDiscard(bool on) const
{
    discard = on;
    if (on)
        nextIndex = 0;
}
