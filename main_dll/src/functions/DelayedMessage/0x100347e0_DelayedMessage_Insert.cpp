#include <string.h>
#include <wchar.h>
#include "DelayedMessage.h"

// 0x100347e0 DelayedMessage::Insert (the Mac client's name) -- keeps a text and its time. Mistake of the DLL: it clears only the first half of the room;
// no harm, because wcsncpy fills the rest with 0
void DelayedMessage::Insert(const wchar_t *text, time_t stamp)
{
    this->stamp = stamp;
    memset(this->text, 0, 0x20000);
    wcsncpy(this->text, text, 0x20000);
    filled = true;
}
