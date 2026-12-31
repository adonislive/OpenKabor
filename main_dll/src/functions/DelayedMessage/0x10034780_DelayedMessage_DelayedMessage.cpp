#include <string.h>
#include "DelayedMessage.h"

// 0x10034780 -- holds no text yet. Mistake of the DLL: it clears only the first half of the room for it; no harm, because the only object is a global
// one, all 0 from the start
DelayedMessage::DelayedMessage()
{
    memset(text, 0, 0x20000);
    filled = false;
    time(&stamp);
}
